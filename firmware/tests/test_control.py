import re
import unittest
from pathlib import Path

from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC

from test_acquisition import AcquisitionModel
from test_boot import FLASH, GPIOA, GPIOB, RCC


IWDG = 0x40003000
LOAD = 1 << 8
REARM = 1 << 0
SELECT = 1 << 1
PG = 1 << 13


class ControlModel(AcquisitionModel):
    """Execute the control binary with explicit virtual SysTick interrupts."""

    def __init__(self, binary, tick_addr, *, selector_low=False, held=False, lsi=True, oled=0x3C):
        super().__init__(binary, tick_addr, oled=oled, shunt=0)
        self.count_poll_ticks = False
        self.lsi_available = lsi
        self.inputs = (0 if selector_low else SELECT) | (0 if held else REARM)
        self.store(GPIOB + 0x10, self.inputs)
        self.load_changes = []
        self.run()

    def read_mmio(self, cpu, access, address, size, value, user_data):
        super().read_mmio(cpu, access, address, size, value, user_data)
        if address == RCC + 0x74 and self.lsi_available and self.load(address) & 1:
            self.store(address, self.load(address) | 2)

    def record_write(self, cpu, access, address, size, value, user_data):
        before = self.latch[GPIOA] & LOAD
        super().record_write(cpu, access, address, size, value, user_data)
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


class ControlTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.binary = Path('build/control/efuse-stm32.bin').read_bytes()
        map_text = Path('build/control/efuse-stm32.map').read_text(encoding='utf-8')
        cls.tick_addr = int(re.search(r'\.bss\.milliseconds\s+(0x[0-9a-f]+)', map_text)[1], 16)

    def model(self, **options):
        return ControlModel(self.binary, self.tick_addr, **options)

    def running(self, **options):
        m = self.model(**options)
        m.tick(80)
        self.assertFalse(m.output)
        m.arm()
        self.assertTrue(m.output, m.log)
        m.pin(PG, True)
        m.tick(10)
        self.assertTrue(m.output)
        return m

    def test_held_button_requires_new_press_and_release(self):
        m = self.model(held=True)
        m.tick(100)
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
                self.assertIn('cause=OC', m.log)
                m.arm()
                self.assertTrue(m.output, m.log)

    def test_pg_never_arrives_or_disappears(self):
        m = self.model()
        m.tick(80)
        m.arm()
        self.assertTrue(m.output, m.log)
        m.tick(70)
        self.assertFalse(m.output)
        self.assertIn('cause=PG_TIMEOUT', m.log)

        m = self.running()
        m.pin(PG, False)
        m.tick(1)
        self.assertFalse(m.output)
        m.tick(15)
        self.assertIn('cause=PG_LOST', m.log)

    def test_stale_data_cuts_in_isr_if_foreground_stops(self):
        m = self.running()
        self.assertIn((IWDG, 0xCCCC), m.writes)
        self.assertIn((IWDG + 8, 99), m.writes)
        feed_count = m.writes.count((IWDG, 0xAAAA))
        m.tick(8, foreground=False)
        self.assertFalse(m.output)
        self.assertEqual(m.writes.count((IWDG, 0xAAAA)), feed_count)
        m.tick(15)
        self.assertIn('cause=SENSOR', m.log)

    def test_voltage_recovery_and_selector_change(self):
        m = self.running()
        m.adc_value[2] = 820  # TP1 < 10.8 V at the nominal divider.
        m.tick(10)
        m.pin(PG, False)
        self.assertFalse(m.output)
        m.adc_value[2] = 865  # > 10.8 V but < 11.4 V.
        m.tick(120)
        self.assertIn('cause=UV', m.log)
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
        self.assertIn('cause=SELECT', m.log)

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
        self.assertIn('cause=OV', m.log)
        m.adc_value[2] = 931
        m.tick(130)
        m.arm()
        self.assertFalse(m.output, 'PG high while OFF must prevent a new attempt')
        m.pin(PG, False)
        m.tick(50)
        m.arm()
        self.assertTrue(m.output)
