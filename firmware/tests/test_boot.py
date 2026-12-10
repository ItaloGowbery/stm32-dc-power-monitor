import struct
import unittest
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_HOOK_MEM_WRITE, UC_MODE_MCLASS, UC_MODE_THUMB, Uc
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_XPSR, UC_CPU_ARM_CORTEX_M4


FLASH = 0x08000000
RAM = 0x20000000
RCC = 0x40023800
GPIOA = 0x40020000
GPIOB = 0x40020400
USART1 = 0x40011000
SYSTICK_RELOAD = 0xE000E014
VTOR = 0xE000ED08
PA_SAFE = (1 << 8) | (1 << 3)
PB_SAFE = (1 << 8) | (1 << 9) | (1 << 10)


class BootModel:
    """Run the ARM binary with just the MMIO behavior needed for startup."""

    def __init__(self, binary, flags=0, hsi_ready=True, latch_high=False):
        self.cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        self.cpu.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_M4)
        self.cpu.mem_map(FLASH, 0x80000)
        self.cpu.mem_map(RAM, 0x20000)
        self.cpu.mem_map(0x40000000, 0x24000)
        self.cpu.mem_map(0xE000E000, 0x1000)
        self.cpu.mem_write(FLASH, binary)
        self.store(RCC, 3 if hsi_ready else 1)
        self.store(RCC + 0x74, flags)
        self.store(GPIOA, 0xA8000000)  # Preserve the SWD pins across initialization.
        self.store(USART1, 0xC0)  # TXE and TC.
        self.latch = {GPIOA: PA_SAFE if latch_high else 0, GPIOB: PB_SAFE if latch_high else 0}
        self.writes = []
        self.transmitted = bytearray()
        self.idle = False
        self.cpu.hook_add(UC_HOOK_MEM_WRITE, self.record_write, begin=0x40000000, end=0x40023FFF)
        self.cpu.hook_add(UC_HOOK_CODE, self.stop_at_idle)

    def store(self, addr, value):
        self.cpu.mem_write(addr, struct.pack('<I', value))

    def load(self, addr):
        return struct.unpack('<I', self.cpu.mem_read(addr, 4))[0]

    def record_write(self, cpu, access, address, size, value, user_data):
        self.writes.append((address, value))
        if address == USART1 + 4:
            self.transmitted.append(value & 0xFF)
        for gpio in (GPIOA, GPIOB):
            if address == gpio + 0x18:
                self.latch[gpio] = (self.latch[gpio] | (value & 0xFFFF)) & ~(value >> 16)

    def stop_at_idle(self, cpu, address, size, user_data):
        if cpu.mem_read(address, size) == b'\x30\xbf':  # WFI, independent of debug symbols.
            self.idle = True
            cpu.emu_stop()

    def run(self, vector=1):
        self.cpu.reg_write(UC_ARM_REG_SP, self.load(FLASH))
        self.cpu.reg_write(UC_ARM_REG_XPSR, 1 << 24)
        self.cpu.emu_start(self.load(FLASH + 4 * vector), FLASH + 0x80000, count=500000)


class BootTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.binary = Path('build/efuse-stm32.bin').read_bytes()

    def assert_outputs_low(self, model, acquisition_started=False):
        self.assertTrue(model.idle, 'O firmware deve chegar a WFI.')
        for gpio, pins in ((GPIOA, PA_SAFE), (GPIOB, PB_SAFE)):
            latch_reset = model.writes.index((gpio + 0x18, pins << 16))
            first_mode = next(i for i, (address, _) in enumerate(model.writes) if address == gpio)
            self.assertLess(latch_reset, first_mode)
            drive = (1 << 3) if acquisition_started and gpio == GPIOA else 0
            self.assertEqual(model.latch[gpio] & pins, drive)
            highs = [value & pins for addr, value in model.writes if addr == gpio + 0x18 and value & pins]
            self.assertEqual(highs, [drive] if drive else [])
            self.assertFalse(any(addr == gpio + 0x14 for addr, _ in model.writes))

    def test_reset_flag_records_and_safe_outputs(self):
        for flags, cause in ((0x0E000000, 'POR+BOR+PIN'), (0x10000000, 'SOFTWARE'),
                             (0x20000000, 'IWDG'), (0, 'UNKNOWN')):
            with self.subTest(cause=cause):
                model = BootModel(self.binary, flags, latch_high=True)
                model.run()
                self.assert_outputs_low(model, acquisition_started=True)
                expected = f'BOOT fw=0.2.0 hw=4768b8b phase=M2 load=OFF reset={cause} rcc_csr=0x{flags:08x}\r\n'
                self.assertEqual(model.transmitted.decode('ascii'), expected)
                self.assertIn((RCC + 0x74, flags | (1 << 24)), model.writes)

    def test_uart_and_systick_configuration(self):
        model = BootModel(self.binary)
        model.run()
        self.assertEqual(model.load(FLASH), 0x20020000)
        self.assertEqual(model.load(VTOR), FLASH)
        self.assertEqual(model.load(SYSTICK_RELOAD), 15999)
        self.assertEqual(model.load(USART1 + 8), 139)
        self.assertEqual((model.load(GPIOA + 0x24) >> 4) & 0xFF, 0x77)
        self.assertEqual((model.load(GPIOA) >> 26) & 0xF, 0xA)

    def test_clock_failure_stays_off(self):
        model = BootModel(self.binary, hsi_ready=False, latch_high=True)
        model.run()
        self.assert_outputs_low(model)
        self.assertEqual(model.transmitted, b'')

    def test_core_fault_clears_outputs(self):
        model = BootModel(self.binary, latch_high=True)
        model.run(vector=3)  # HardFault vector, exercised without an injected stack frame.
        self.assert_outputs_low(model)
        self.assertEqual(model.transmitted, b'')


if __name__ == '__main__':
    unittest.main()
