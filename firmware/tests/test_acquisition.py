import re
import struct
import unittest
from pathlib import Path

from unicorn import UC_HOOK_MEM_READ
from unicorn.arm_const import UC_ARM_REG_PC

from test_boot import FLASH, GPIOA, BootModel


I2C = 0x40005400
CR1, DR, SR1, SR2 = I2C, I2C + 0x10, I2C + 0x14, I2C + 0x18
START, STOP, ACK, POS, SWRST = 0x100, 0x200, 0x400, 0x800, 0x8000
SB, ADDR, BTF, TXE, NACK = 1, 2, 4, 0x80, 0x400
ADC = 0x40012000
VREF_CAL = 0x1FFF7A2A


class AcquisitionModel(BootModel):
    """Model I²C transactions and ADC samples around the actual ARM instructions."""

    def __init__(self, binary, tick_addr, *, ina=True, oled=0x3C, ready=True,
                 overflow=False, shunt=2500, bad_vref=False, stuck=False):
        super().__init__(binary)
        self.tick_addr = tick_addr
        self.registers = {1: shunt & 0xFFFF, 2: (2950 << 3) | (2 if ready else 0) | int(overflow)}
        self.converted_shunt = shunt
        self.converted_current = 0
        self.current_error_counts = 0
        self.devices = ({0x40} if ina else set()) | ({oled} if oled else set())
        self.pointer = 0
        self.status = 0
        self.reading = False
        self.active = False
        self.expect_address = False
        self.target = None
        self.payload = []
        self.return_bytes = []
        self.transactions = []
        self.rx_ack_modes = []
        self.adc_channels = []
        self.adc_value = {17: 0 if bad_vref else 1500, 2: 931, 0: 0}
        self.stuck = stuck
        self.polls = 0
        self.count_poll_ticks = True
        self.cpu.mem_map(VREF_CAL & ~0xFFF, 0x1000)
        self.cpu.mem_write(VREF_CAL, struct.pack('<H', 1500))
        self.cpu.hook_add(UC_HOOK_MEM_READ, self.read_mmio, begin=0x40000000, end=0x40023FFF)

    def read_mmio(self, cpu, access, address, size, value, user_data):
        if address == CR1:
            self.store(CR1, self.load(CR1) & ~(START | STOP))
        elif address in (SR1, SR2):
            self.polls += 1
            if self.count_poll_ticks and self.polls % 128 == 0:
                self.store(self.tick_addr, self.load(self.tick_addr) + 1)
            if address == SR1:
                self.store(SR1, self.status)
            else:
                self.store(SR2, 3 if self.active else (2 if self.stuck else 0))
                if self.status & ADDR:
                    self.status = BTF if self.reading else BTF | TXE
                    if self.reading:
                        self.rx_ack_modes.append(self.load(CR1) & (POS | ACK))
        elif address == DR and self.return_bytes:
            self.store(DR, self.return_bytes.pop(0))

    def record_write(self, cpu, access, address, size, value, user_data):
        super().record_write(cpu, access, address, size, value, user_data)
        if address == CR1:
            if value & SWRST:
                self.active = False
                self.status = 0
            elif value & START:
                self.active = True
                self.expect_address = True
                self.status = SB
                self.target = None
                self.payload = []
            elif value & STOP and self.active:
                self.transactions.append((self.target, self.reading, tuple(self.payload)))
                if self.target == 0x40 and self.payload:
                    self.pointer = self.payload[0]
                    if len(self.payload) == 3:
                        word = self.payload[1] << 8 | self.payload[2]
                        self.registers[self.pointer] = word
                        if self.pointer == 0 and (word & 7) == 3:
                            raw = self.registers[1]
                            self.converted_shunt = raw - 65536 if raw & 0x8000 else raw
                            self.converted_current = self.converted_shunt * self.registers.get(5, 0) // 4096
                self.active = False
        elif address == SR1:
            self.status &= value
        elif address == DR and self.expect_address:
            self.expect_address = False
            self.target, self.reading = value >> 1, bool(value & 1)
            self.status = ADDR if self.target in self.devices else NACK
            if self.target == 0x40 and self.reading:
                if self.pointer == 1:
                    word = self.converted_shunt & 0xFFFF
                elif self.pointer == 4:
                    word = (self.converted_current + self.current_error_counts) & 0xFFFF
                else:
                    word = self.registers[self.pointer]
                self.return_bytes = [word >> 8, word & 0xFF]
        elif address == DR and self.active:
            self.payload.append(value & 0xFF)
        elif address == ADC + 8 and value & (1 << 30):
            channel = self.load(ADC + 0x34)
            self.adc_channels.append(channel)
            self.store(ADC + 0x4C, self.adc_value[channel])
            self.store(ADC, 2)

    def next_report(self):
        assert self.idle
        self.idle = False
        self.store(self.tick_addr, self.load(self.tick_addr) + 1000)
        resume = (self.cpu.reg_read(UC_ARM_REG_PC) + 2) | 1
        self.cpu.emu_start(resume, FLASH + 0x80000, count=500000)
        assert self.idle
        return self.transmitted.decode('ascii').splitlines()[-1]


class AcquisitionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.binary = Path('build/efuse-stm32.bin').read_bytes()
        map_text = Path('build/efuse-stm32.map').read_text(encoding='utf-8')
        cls.tick_addr = int(re.search(r'\.bss\.milliseconds\s+(0x[0-9a-f]+)', map_text)[1], 16)

    def make_model(self, **options):
        model = AcquisitionModel(self.binary, self.tick_addr, **options)
        model.run()
        return model

    def assert_no_load(self, model):
        self.assertFalse(model.latch[GPIOA] & (1 << 8))
        self.assertFalse(any(addr == GPIOA + 0x18 and value & (1 << 8) for addr, value in model.writes))

    def test_valid_sample_and_oled_probe(self):
        model = self.make_model()
        out = model.next_report()
        self.assertRegex(out, r'ACQ ms=1000 load=OFF adc=OK vdda_mv=3300 vin_mv=1199\d vout_adc_mv=0 '
                              r'ina=OK vout_mv=11800 shunt_ua=500000 register_ua=500000 oled_ack=0x3c')
        self.assertEqual(model.adc_channels, [17, 2, 0])
        self.assertTrue(model.rx_ack_modes and all(mode == POS for mode in model.rx_ack_modes))
        self.assertIn((0x40, False, (0, 0x31, 0x9B)), model.transactions)
        self.assertIn((0x40, False, (5, 0x20, 0)), model.transactions)
        self.assertEqual((model.load(I2C + 0x1C), model.load(I2C + 0x20)), (80, 17))
        self.assert_no_load(model)

    def test_negative_shunt_and_second_oled_address(self):
        model = self.make_model(shunt=-1250, oled=0x3D)
        self.assertIn('shunt_ua=-250000 register_ua=-250000 oled_ack=0x3d', model.next_report())
        self.assert_no_load(model)

    def test_absent_ina_does_not_hide_adc_or_oled(self):
        model = self.make_model(ina=False, oled=None)
        out = model.next_report()
        self.assertIn('adc=OK', out)
        self.assertIn('ina=NACK oled_ack=ABSENT', out)
        self.assertNotIn('shunt_ua=', out)
        self.assert_no_load(model)

    def test_invalid_and_stale_samples_are_omitted(self):
        for options, expected in (({'ready': False}, 'TIMEOUT'), ({'overflow': True}, 'INVALID'),
                                  ({'shunt': 16000}, 'INVALID')):
            with self.subTest(options=options):
                model = self.make_model(**options)
                out = model.next_report()
                self.assertIn('ina=' + expected, out)
                self.assertNotIn('shunt_ua=', out)
                self.assert_no_load(model)

    def test_bad_reference_and_busy_bus(self):
        model = self.make_model(bad_vref=True, stuck=True)
        self.assertIn('adc=INVALID ina=TIMEOUT oled_ack=I2C_ERROR', model.next_report())
        self.assert_no_load(model)

    def test_lost_calibration_rejects_sample_then_recovers(self):
        model = self.make_model()
        self.assertIn('ina=OK', model.next_report())
        model.registers[5] = 0
        out = model.next_report()
        self.assertIn('ina=INVALID', out)
        self.assertNotIn('shunt_ua=', out)
        self.assertIn('ina=OK', model.next_report())
        self.assertEqual(model.registers[5], 8192)
        self.assert_no_load(model)
