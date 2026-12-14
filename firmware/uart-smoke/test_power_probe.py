"""Execute the compiled power diagnostic and original selected 8051 bytes offline."""

from collections import Counter
import hashlib
import json
from pathlib import Path
import unittest
import zlib


ROOT = Path(__file__).resolve().parent
BUILD = ROOT / "build-power-probe"
SOURCE = (ROOT.parents[1] /
          "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin")
IMAGE_SHA256 = "c4bef29a1abf8426b433a0867b34d535d2034e55990f6bc8fb568285c089ee5e"
POWER_REGISTERS = {0xc656, 0xc65b, 0xc62d}
ALLOWED_WRITES = POWER_REGISTERS | {0xc001, 0xc004, 0xc007, 0xca2e}


class Machine:
    """The instructions actually used here, with separate SFR and IDATA storage."""

    def __init__(self, body, memory, *, pacing=False):
        self.body = body
        self.idata = bytearray([0xa5]) * 256
        self.sfr = bytearray([0x5a]) * 256
        self.sfr[0x93] = 0
        self.memory = dict(memory)
        self.events = []
        self.calls = Counter()
        self.max_sp = 0
        self.pacing = pacing
        self.fast_forwarded = 0
        if pacing:
            # These exact loops access only IDATA19/1A, A, R5/R6/R7 and flags.
            # They increment a software counter toFFFF and contain no MMIO,
            # code reads, calls, interrupt changes or other external effects.
            assert body[0xd7:0xf5] == bytes.fromhex(
                "e4f519f51aae19af1abeff04bfff01220074012519f519e4351af51a80e7")
            assert body[0x136:0x15c] == bytes.fromhex(
                "7f00e4f519f51aad19ae1abdff05beff02800e0074012519f519e4351af51a80e60fbf20dd22")

    def direct(self, address):
        return self.idata[address] if address < 128 else self.sfr[address]

    def store(self, address, value):
        (self.idata if address < 128 else self.sfr)[address] = value & 255

    def reg(self, index):
        return ((self.sfr[0xd0] >> 3) & 3) * 8 + index

    @property
    def accumulator(self):
        return self.sfr[0xe0]

    @accumulator.setter
    def accumulator(self, value):
        value &= 255
        self.sfr[0xe0] = value
        self.sfr[0xd0] = (self.sfr[0xd0] & 0xfe) | (value.bit_count() & 1)

    @property
    def dptr(self):
        return (self.sfr[0x83] << 8) | self.sfr[0x82]

    @dptr.setter
    def dptr(self, value):
        self.sfr[0x83], self.sfr[0x82] = value >> 8, value & 255

    def carry(self, condition):
        self.sfr[0xd0] = (self.sfr[0xd0] & 127) | (128 if condition else 0)

    def push(self, value):
        self.sfr[0x81] = (self.sfr[0x81] + 1) & 255
        self.idata[self.sfr[0x81]] = value
        self.max_sp = max(self.max_sp, self.sfr[0x81])

    def pop(self):
        value = self.idata[self.sfr[0x81]]
        self.sfr[0x81] = (self.sfr[0x81] - 1) & 255
        return value

    @property
    def text(self):
        return bytes(value for kind, address, value in self.events
                     if kind == "write" and address == 0xc001)

    def call_frame(self):
        self.sfr[0x81] = 0x72
        self.push(0xff)
        self.push(0xff)

    def run(self, entry, stop):
        self.pc = entry
        for _ in range(200000):
            if stop(self):
                return
            if self.pacing and self.pc == 0xdc:
                assert self.idata[0x19] == self.idata[0x1a] == 0
                self.idata[0x19] = self.idata[0x1a] = 255
                self.idata[self.reg(6)] = self.idata[self.reg(7)] = 255
                self.accumulator = 255
                self.carry(False)
                self.pc = 0xe6
                self.fast_forwarded += 1
            if self.pacing and self.pc == 0x136:
                self.idata[0x19] = self.idata[0x1a] = 255
                self.idata[self.reg(5)] = self.idata[self.reg(6)] = 255
                self.idata[self.reg(7)] = 32
                self.accumulator = 255
                self.carry(False)
                self.pc = 0x15b
                self.fast_forwarded += 1
            site, opcode = self.pc, self.body[self.pc]
            self.pc += 1

            def byte():
                value = self.body[self.pc]
                self.pc += 1
                return value

            def address():
                return (byte() << 8) | byte()

            def relative(value):
                return value if value < 128 else value - 256

            if opcode in (0x02, 0x12):
                target = address()
                if opcode == 0x12:
                    self.push(self.pc & 255)
                    self.push(self.pc >> 8)
                    self.calls[target] += 1
                self.pc = target
            elif opcode == 0x22:
                self.pc = (self.pop() << 8) | self.pop()
            elif opcode == 0x75:
                destination, value = byte(), byte()
                self.store(destination, value)
            elif opcode == 0x90:
                self.dptr = address()
            elif opcode == 0xe0:
                assert self.sfr[0x93] == 0
                value = self.memory.get(self.dptr, 0)
                self.events.append(("read", self.dptr, value))
                self.accumulator = value
            elif opcode == 0xf0:
                assert self.sfr[0x93] == 0
                assert self.dptr in ALLOWED_WRITES, f"Unexpected write to {self.dptr:04X}"
                self.memory[self.dptr] = self.accumulator
                self.events.append(("write", self.dptr, self.accumulator))
            elif opcode in (0x44, 0x54):
                value = byte()
                self.accumulator = (self.accumulator | value if opcode == 0x44
                                    else self.accumulator & value)
            elif opcode == 0x74:
                self.accumulator = byte()
            elif opcode == 0xe4:
                self.accumulator = 0
            elif opcode == 0xe5:
                self.accumulator = self.direct(byte())
            elif opcode == 0xf5:
                self.store(byte(), self.accumulator)
            elif opcode == 0x93:
                assert self.sfr[0x93] == 0
                self.accumulator = self.body[self.dptr + self.accumulator]
            elif opcode == 0xa3:
                self.dptr = (self.dptr + 1) & 65535
            elif 0xa8 <= opcode <= 0xaf:
                self.idata[self.reg(opcode & 7)] = self.direct(byte())
            elif 0x78 <= opcode <= 0x7f:
                self.idata[self.reg(opcode & 7)] = byte()
            elif 0x88 <= opcode <= 0x8f:
                self.store(byte(), self.idata[self.reg(opcode & 7)])
            elif 0xe8 <= opcode <= 0xef:
                self.accumulator = self.idata[self.reg(opcode & 7)]
            elif 0xf8 <= opcode <= 0xff:
                self.idata[self.reg(opcode & 7)] = self.accumulator
            elif opcode in (0xe6, 0xe7):
                self.accumulator = self.idata[self.idata[self.reg(opcode & 1)]]
            elif opcode in (0xf6, 0xf7):
                self.idata[self.idata[self.reg(opcode & 1)]] = self.accumulator
            elif opcode in (0x86, 0x87):
                self.store(byte(), self.idata[self.idata[self.reg(opcode & 1)]])
            elif 0x58 <= opcode <= 0x5f:
                self.accumulator &= self.idata[self.reg(opcode & 7)]
            elif 0x28 <= opcode <= 0x2f:
                value = self.accumulator + self.idata[self.reg(opcode & 7)]
                self.carry(value > 255)
                self.accumulator = value
            elif opcode == 0x04:
                self.accumulator += 1
            elif 0x08 <= opcode <= 0x0f:
                register = self.reg(opcode & 7)
                self.idata[register] = (self.idata[register] + 1) & 255
            elif opcode == 0xc4:
                self.accumulator = (self.accumulator << 4) | (self.accumulator >> 4)
            elif opcode in (0xc0, 0xd0):
                operand = byte()
                if opcode == 0xc0:
                    self.push(self.direct(operand))
                else:
                    self.store(operand, self.pop())
            elif 0xb8 <= opcode <= 0xbf:
                value, offset = byte(), byte()
                current = self.idata[self.reg(opcode & 7)]
                self.carry(current < value)
                if current != value:
                    self.pc += relative(offset)
            elif opcode in (0x60, 0x70, 0x80):
                offset = byte()
                if opcode == 0x80 or ((self.accumulator == 0) == (opcode == 0x60)):
                    self.pc += relative(offset)
            elif opcode == 0x30:
                bit, offset = byte(), byte()
                assert 0xe0 <= bit <= 0xe7
                if not self.accumulator & (1 << (bit & 7)):
                    self.pc += relative(offset)
            else:
                raise AssertionError(f"Unsupported opcode {opcode:02X} at {site:04X}")
        raise AssertionError("Execution exceeded its bounded instruction count")


def snapshot_line(label, presence, output, control, mode):
    return (f"{label} C650={presence:02X} PRESENT_N={'HIGH' if presence & 4 else 'LOW'}"
            f" C656={output:02X} C656.5={int(bool(output & 32))}"
            f" C65B={control:02X} C62D={mode:02X}\r\n").encode()


class PowerProbeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.body = (BUILD / "power-probe.bin").read_bytes()
        cls.wrapped = (BUILD / "power-probe-wrapped.bin").read_bytes()
        vendor = SOURCE.read_bytes()
        assert hashlib.sha256(vendor).hexdigest() == "8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982"
        cls.vendor = vendor[4:-6]

    def test_image_integrity_and_working_uart_v2_artifacts_are_preserved(self):
        body, wrapped = self.body, self.wrapped
        self.assertEqual((len(body), len(wrapped)), (1039, 1049))
        self.assertEqual(hashlib.sha256(wrapped).hexdigest(), IMAGE_SHA256)
        self.assertEqual(int.from_bytes(wrapped[:4], "little"), len(body))
        self.assertEqual(wrapped[4:-6], body)
        self.assertEqual(wrapped[-6:-4], bytes([0xa5, sum(body) & 255]))
        self.assertEqual(int.from_bytes(wrapped[-4:], "little"), zlib.crc32(body))
        self.assertEqual(body[:3], bytes.fromhex("02004e"))
        self.assertLess(len(body), 0x8000)
        manifest = json.loads((BUILD / "manifest.json").read_text())
        self.assertEqual(manifest["profile"], "power-probe")
        self.assertEqual(manifest["wrapped_sha256"], IMAGE_SHA256)
        self.assertEqual(hashlib.sha256((ROOT / "main.c").read_bytes()).hexdigest(),
                         "32a6c56c2f8df3b539a3881808dd6d7e63217c59aceec4ac2912c8b7abdf3a68")
        self.assertEqual(hashlib.sha256((ROOT / "build-v2/uart-smoke-wrapped.bin").read_bytes()).hexdigest(),
                         "74c43838773b8b495633c7a80314a1d8af2fa8c2879684cbc2723b5ff3a57574")

    def test_compiled_power_effects_match_selected_vendor_bytes_for_256_states(self):
        for seed in range(256):
            with self.subTest(seed=seed):
                initial = {0xc656: seed, 0xc65b: (73 * seed + 19) & 255,
                           0xc62d: (151 * seed + 79) & 255, 0xc650: seed ^ 4}
                original, compiled = Machine(self.vendor, initial), Machine(self.body, initial)
                original.run(0x519f, lambda machine: machine.pc == 0x51b8)
                compiled.call_frame()
                compiled.run(0x210, lambda machine: machine.pc == 0xffff)
                self.assertEqual(compiled.events, original.events)
                original.run(0xe03b, lambda machine: machine.pc == 0xe047)
                compiled.call_frame()
                compiled.run(0x22a, lambda machine: machine.pc == 0xffff)
                self.assertEqual(compiled.events, original.events)
                self.assertEqual(compiled.memory, original.memory)
                writes = [event for event in compiled.events if event[0] == "write"]
                self.assertEqual(len(writes), 5)
                self.assertEqual([event[1] for event in writes],
                                 [0xc656, 0xc65b, 0xc62d, 0xc656, 0xc65b])
                self.assertEqual(compiled.memory[0xc656] & 0xdf, initial[0xc656] & 0xdf)
                self.assertEqual(compiled.memory[0xc65b] & 0xdf, initial[0xc65b] & 0xdf)
                self.assertEqual(compiled.memory[0xc62d] & 0xe0, initial[0xc62d] & 0xe0)
                self.assertEqual(compiled.memory[0xc650], initial[0xc650])

    def test_full_binary_prints_cached_transitions_and_two_live_held_samples(self):
        for presence, output, control, mode in ((0xa1, 0xa5, 0x5a, 0xb3),
                                                (0xa5, 0x5a, 0xa5, 0x4c)):
            with self.subTest(presence=hex(presence)):
                memory = {0xc650: presence, 0xc656: output, 0xc65b: control, 0xc62d: mode,
                          0xc004: 0, 0xc006: 0x10, 0xc007: 0x0b, 0xc00e: 0, 0xca2e: 2}
                machine = Machine(self.body, memory, pacing=True)
                pauses, before_power = [], []

                def stop(current):
                    if current.pc in (0x210, 0x22a):
                        before_power.append((current.pc, current.text))
                    if current.pc == 0x136:
                        pauses.append(current.text)
                        if len(pauses) == 2:
                            return True
                        current.memory[0xc650] ^= 4
                    return False

                machine.run(0, stop)
                off = (output & 0xdf, control | 0x20, (mode & 0xe0) | 7)
                on = (output | 0x20, off[1], off[2])
                boot_line = snapshot_line("BOOT", presence, output, control, mode)
                off_line = snapshot_line("OFF", presence, *off)
                on_line = snapshot_line("ON", presence, *on)
                self.assertIn(boot_line, before_power[0][1])
                self.assertIn(off_line + b"Requesting HDDPC ON once.\r\n", before_power[1][1])
                self.assertEqual([entry[0] for entry in before_power], [0x210, 0x22a])
                self.assertEqual(machine.calls[0x210], 1)
                self.assertEqual(machine.calls[0x22a], 1)
                text = machine.text
                self.assertTrue(text.startswith(b"U\r\nFLAMINGO SDCC POWER PROBE v1\r\n"))
                self.assertEqual(text.count(boot_line), 3)
                self.assertEqual(text.count(off_line), 3)
                self.assertEqual(text.count(on_line), 2)
                self.assertIn(snapshot_line("HELD", presence, *on), pauses[0])
                second_pass = text[len(pauses[0]):]
                self.assertIn(snapshot_line("HELD", presence ^ 4, *on), second_pass)
                self.assertIn(boot_line, second_pass)
                self.assertIn(on_line, second_pass)
                self.assertEqual(text.count(b"UART C006=10 C00E=00 C007=03 CA2E=03\r\n"), 2)
                self.assertEqual(text.count(b"Power request held ON; register values are not voltages."), 2)
                power_writes = [event for event in machine.events
                                if event[0] == "write" and event[1] in POWER_REGISTERS]
                self.assertEqual(power_writes, [("write", 0xc656, off[0]),
                                                ("write", 0xc65b, off[1]),
                                                ("write", 0xc62d, off[2]),
                                                ("write", 0xc656, on[0]),
                                                ("write", 0xc65b, on[1])])
                self.assertEqual(machine.sfr[0x81], 0x1e)
                self.assertGreaterEqual(machine.max_sp, 0x1e)
                self.assertLess(machine.max_sp, 0x40)
                self.assertEqual(machine.sfr[0xa8], 0)
                self.assertGreater(machine.fast_forwarded, 0)


if __name__ == "__main__":
    unittest.main()
