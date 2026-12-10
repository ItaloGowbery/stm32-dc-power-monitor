import csv
import io
import os
import re
import unittest
from pathlib import Path

from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC

from test_acquisition import AcquisitionModel
from test_boot import FLASH, GPIOA, GPIOB, RCC, USART1


IWDG = 0x40003000
LOAD = 1 << 8
REARM = 1 << 0
SELECT = 1 << 1
PG = 1 << 13
MENU = 1 << 1
DISPLAY_STARTUP = 1220


class ControlModel(AcquisitionModel):
    """Execute the control binary with explicit virtual SysTick interrupts."""

    def __init__(self, binary, tick_addr, *, selector_low=False, held=False, lsi=True, oled=0x3C):
        super().__init__(binary, tick_addr, oled=oled, shunt=0)
        self.count_poll_ticks = False
        self.lsi_available = lsi
        self.inputs = (0 if selector_low else SELECT) | (0 if held else REARM)
        self.store(GPIOB + 0x10, self.inputs)
        self.store(GPIOA + 0x10, MENU)
        self.load_changes = []
        self.bus_log = []
        self.run()

    def read_mmio(self, cpu, access, address, size, value, user_data):
        super().read_mmio(cpu, access, address, size, value, user_data)
        if address == RCC + 0x74 and self.lsi_available and self.load(address) & 1:
            self.store(address, self.load(address) | 2)

    def record_write(self, cpu, access, address, size, value, user_data):
        before = self.latch[GPIOA] & LOAD
        transactions = len(self.transactions)
        super().record_write(cpu, access, address, size, value, user_data)
        if len(self.transactions) != transactions:
            self.bus_log.append((self.load(self.tick_addr), self.transactions[-1]))
        for gpio in (GPIOA, GPIOB):
            if address == gpio + 0x18:
                self.store(gpio + 0x14, self.latch[gpio])
        after = self.latch[GPIOA] & LOAD
        if before != after:
            self.load_changes.append((self.load(self.tick_addr), bool(after)))

    def pin(self, pin, high):
        self.inputs = self.inputs | pin if high else self.inputs & ~pin
        self.store(GPIOB + 0x10, self.inputs)

    def tick(self, count, foreground=True):
        for _ in range(count):
            assert self.idle
            context = self.cpu.context_save()
            stop = FLASH + 0x7FFF0
            self.cpu.reg_write(UC_ARM_REG_LR, stop | 1)
            old_time = self.load(self.tick_addr)
            self.cpu.emu_start(self.load(FLASH + 15 * 4), stop, count=50000)
            assert self.load(self.tick_addr) == (old_time + 1) & 0xFFFFFFFF
            self.cpu.context_restore(context)
            if foreground:
                self.idle = False
                resume = (self.cpu.reg_read(UC_ARM_REG_PC) + 2) | 1
                self.cpu.emu_start(resume, FLASH + 0x80000, count=100000)
                assert self.idle, 'Foreground stopped making progress'

    def arm(self):
        self.pin(REARM, False)
        self.tick(30)
        self.pin(REARM, True)
        self.tick(30)

    @property
    def output(self):
        return bool(self.latch[GPIOA] & LOAD)

    @property
    def log(self):
        return self.transmitted.decode('ascii')

    def records(self):
        complete = self.log[:self.log.rfind('\n') + 1]
        return list(csv.DictReader(io.StringIO(complete[complete.find('\n') + 1:])))

    def events(self):
        return [row for row in self.records() if row['kind'] == 'EVENT']

    def glyph_columns(self, page, col, count):
        ram = [None] * 128
        for address, read, data in self.transactions:
            if address not in (0x3C, 0x3D) or read or len(data) != 11 or data[1] != (0xB0 | page):
                continue
            start = (data[5] & 15) << 4 | data[3]
            ram[start:start+4] = data[7:]
        return ram[col:col+count]


class ControlTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        build = Path(os.environ.get('EFUSE_TEST_CONTROL_BUILD', 'build/control'))
        cls.binary = (build / 'efuse-stm32.bin').read_bytes()
        map_text = (build / 'efuse-stm32.map').read_text(encoding='utf-8')
        cls.rows = 32 if build.name == 'control-32' else 64
        cls.tick_addr = int(re.search(r'\.bss\.milliseconds\s+(0x[0-9a-f]+)', map_text)[1], 16)

    def model(self, **options):
        return ControlModel(self.binary, self.tick_addr, **options)

    def running(self, **options):
        m = self.model(**options)
        m.tick(DISPLAY_STARTUP)
        self.assertFalse(m.output)
        m.arm()
        self.assertTrue(m.output, m.log)
        m.pin(PG, True)
        m.tick(10)
        self.assertTrue(m.output)
        return m

    def test_held_button_requires_new_press_and_release(self):
        m = self.model(held=True)
        m.tick(DISPLAY_STARTUP)
        self.assertFalse(m.output)
        m.pin(REARM, True)
        m.tick(40)
        self.assertFalse(m.output)
        m.arm()
        self.assertTrue(m.output, m.log)
        self.assertEqual([state for _, state in m.load_changes], [True])

    def test_thresholds_and_no_automatic_restart(self):
        for low, threshold_counts in ((True, 2500), (False, 7500)):
            with self.subTest(low=low):
                m = self.running(selector_low=low)
                m.registers[1] = threshold_counts - 1
                m.tick(12)
                self.assertTrue(m.output)
                m.registers[1] = threshold_counts
                start = m.load(m.tick_addr)
                m.tick(8)
                self.assertFalse(m.output, m.log)
                self.assertLessEqual(m.load_changes[-1][0] - start, 8)
                m.registers[1] = 0
                m.pin(PG, False)
                m.tick(130)
                self.assertFalse(m.output)
                self.assertIn('OC', [event['cause'] for event in m.events()])
                m.arm()
                self.assertTrue(m.output, m.log)

    def test_pg_never_arrives_or_disappears(self):
        m = self.model()
        m.tick(DISPLAY_STARTUP)
        m.arm()
        self.assertTrue(m.output, m.log)
        m.tick(70)
        self.assertFalse(m.output)
        self.assertIn('PG_TIMEOUT', [event['cause'] for event in m.events()])

        m = self.running()
        m.pin(PG, False)
        m.tick(1)
        self.assertFalse(m.output)
        m.tick(15)
        self.assertIn('PG_LOST', [event['cause'] for event in m.events()])

    def test_stale_data_cuts_in_isr_if_foreground_stops(self):
        m = self.running()
        self.assertIn((IWDG, 0xCCCC), m.writes)
        self.assertIn((IWDG + 8, 99), m.writes)
        feed_count = m.writes.count((IWDG, 0xAAAA))
        m.tick(8, foreground=False)
        self.assertFalse(m.output)
        self.assertEqual(m.writes.count((IWDG, 0xAAAA)), feed_count)
        m.tick(15)
        self.assertIn('SENSOR', [event['cause'] for event in m.events()])

    def test_voltage_recovery_and_selector_change(self):
        m = self.running()
        m.adc_value[2] = 820  # TP1 < 10.8 V at the nominal divider.
        m.tick(10)
        m.pin(PG, False)
        self.assertFalse(m.output)
        m.adc_value[2] = 865  # > 10.8 V but < 11.4 V.
        m.tick(120)
        self.assertIn('UV', [event['cause'] for event in m.events()])
        m.arm()
        self.assertFalse(m.output)
        m.adc_value[2] = 931
        m.tick(60)
        self.assertFalse(m.output)
        m.arm()
        self.assertTrue(m.output, m.log)
        m.pin(PG, True)
        m.tick(12)
        m.pin(SELECT, False)
        m.tick(30)
        self.assertFalse(m.output)
        self.assertIn('SELECT', [event['cause'] for event in m.events()])

    def test_display_or_watchdog_unavailable_blocks_arming(self):
        for options in ({'oled': None}, {'lsi': False}):
            with self.subTest(options=options):
                m = self.model(**options)
                m.tick(80)
                m.arm()
                self.assertFalse(m.output)
                self.assertEqual(m.load_changes, [])

    def test_overvoltage_while_on_and_pg_high_while_off(self):
        m = self.running()
        m.adc_value[2] = 1040  # > 13.2 V at the nominal divider.
        m.tick(20)
        self.assertFalse(m.output)
        self.assertIn('OV', [event['cause'] for event in m.events()])
        m.adc_value[2] = 931
        m.tick(130)
        m.arm()
        self.assertFalse(m.output, 'PG high while OFF must prevent a new attempt')
        m.pin(PG, False)
        m.tick(50)
        m.arm()
        self.assertTrue(m.output)

    def test_display_protocol_menu_and_trip_during_serial_block(self):
        m = self.running(oled=0x3D)
        self.assertIn((0x3D, False, (0, 0xAF)), m.transactions)
        display_writes = [(tick, data) for tick, (target, _, data) in m.bus_log if target == 0x3D and data]
        self.assertTrue(any(data[4:6] == (0xA8, self.rows - 1) for _, data in display_writes))
        self.assertEqual({data[1] & 15 for _, data in display_writes if len(data) == 11},
                         set(range(self.rows // 8)))
        trigger_ticks = {tick for tick, (target, _, data) in m.bus_log if target == 0x40 and data == (0, 0x31, 0x9b)}
        self.assertTrue(all(tick in trigger_ticks and len(data) <= 11 for tick, data in display_writes))
        self.assertEqual(m.glyph_columns(1, 0, 5), [0x1F, 0x20, 0x40, 0x20, 0x1F])  # V
        m.store(GPIOA + 0x10, 0)
        m.tick(29)
        m.store(GPIOA + 0x10, MENU)
        m.tick(130)
        self.assertTrue(m.output, 'MENU must have no control over PA8')
        self.assertEqual(m.glyph_columns(1, 0, 5), [0x7F, 0x49, 0x49, 0x49, 0x41])  # E
        m.store(USART1, 0)
        m.registers[1] = 7500
        start = m.load(m.tick_addr)
        m.tick(8)
        self.assertFalse(m.output)
        self.assertLessEqual(m.load_changes[-1][0] - start, 8)
        m.store(USART1, 0xC0)
        m.tick(80)
        self.assertEqual(m.glyph_columns(0, 0, 5), [1, 1, 0x7F, 1, 1])  # T
        self.assertIn('OC', [event['cause'] for event in m.events()])

    def test_csv_power_energy_and_measurement_gap(self):
        m = self.running()
        m.registers[1] = 2500
        m.tick(370)
        samples = [row for row in m.records() if row['i_ma'] == '500' and row['kind'] == 'SAMPLE']
        self.assertGreaterEqual(len(samples), 3)
        self.assertEqual(samples[-1]['vout_mv'], '11800')
        self.assertEqual(samples[-1]['p_mw'], '5900')
        elapsed = int(samples[-1]['t_ms']) - int(samples[0]['t_ms'])
        delta = int(samples[-1]['e_uwh']) - int(samples[0]['e_uwh'])
        self.assertLessEqual(abs(delta - 5900 * elapsed / 3600), 2)
        m.registers[1] = -1250 & 0xFFFF
        m.tick(120)
        reverse = [row for row in m.records() if row['p_mw'] == '-2950']
        self.assertTrue(reverse)
        m.tick(100)
        self.assertEqual(reverse[0]['e_uwh'], m.records()[-1]['e_uwh'])
        m.registers[2] |= 1  # INA219 overflow
        m.tick(110)
        self.assertFalse(m.output)
        self.assertIn('GAP', [event['cause'] for event in m.events()])
        self.assertTrue(any(row['cause'] == 'SENSOR' and row['valid'] == '1' and
                            row['vout_mv'] == '' for row in m.events()))

    def test_oled_nack_warns_and_ina219_remains_active(self):
        m = self.running()
        m.devices.remove(0x3C)
        m.store(GPIOA + 0x10, 0)
        m.tick(30)
        m.store(GPIOA + 0x10, MENU)
        m.tick(100)
        self.assertTrue(m.output)
        self.assertIn('OLED_LOST', [event['cause'] for event in m.events()])
        m.devices.remove(0x40)
        m.tick(25)
        self.assertFalse(m.output)
        self.assertIn('SENSOR', [event['cause'] for event in m.events()])

    def test_lost_ina_calibration_trips_with_sensor_still_responding(self):
        m = self.running()
        self.assertEqual(m.registers[5], 8192)
        m.registers[5] = 0
        start = m.load(m.tick_addr)
        m.tick(37)
        self.assertFalse(m.output)
        self.assertLessEqual(m.load_changes[-1][0] - start, 36)
        m.pin(PG, False)
        m.tick(150)
        self.assertEqual(m.registers[5], 8192)
        self.assertFalse(m.output)
        self.assertEqual([row['cause'] for row in m.events() if row['cause'] in ('INA_CAL', 'SENSOR')],
                         ['INA_CAL', 'SENSOR'])
        m.arm()
        self.assertTrue(m.output)

    def test_signed_current_agreement_and_alternating_register_reads(self):
        m = self.running()
        initial = len(m.bus_log)
        m.registers[1] = -2500 & 0xFFFF
        m.current_error_counts = 2  # One shunt LSB, within the comparison tolerance.
        m.tick(100)
        self.assertTrue(m.output)
        self.assertTrue(any(row['i_ma'] == '-500' for row in m.records()))
        audits = [(tick, data[0]) for tick, (target, read, data) in m.bus_log[initial:]
                  if target == 0x40 and not read and data in ((4,), (5,))]
        self.assertGreaterEqual(len(audits), 5)
        for (prev_tick, prev_reg), (tick, reg) in zip(audits, audits[1:]):
            self.assertEqual(tick - prev_tick, 16)
            self.assertNotEqual(reg, prev_reg)

        m.current_error_counts = 3
        m.tick(36)
        self.assertFalse(m.output)
        m.tick(15)
        aux = [row for row in m.events() if row['cause'] == 'INA_MISMATCH']
        self.assertEqual(len(aux), 1)
        self.assertEqual((aux[0]['valid'], aux[0]['i_ma']), ('1', ''))
        self.assertTrue(any(row['state'] == 'TRIP' and row['cause'] == 'SENSOR' for row in m.events()))
