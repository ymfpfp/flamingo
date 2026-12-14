"""Execute the assembled PD trace instructions offline with a strict MMIO model."""

from collections import Counter
import hashlib
from pathlib import Path
import tempfile
import unittest

import build_pd_trace_patch as builder
import test_hddpc_patch as fixtures


ROOT = Path(__file__).resolve().parent
RX = bytes.fromhex("A8 1D 00 E0 05 06")
TX = bytes.fromhex("8F 50 41 A8 00 FF 4C 17 40 50 00 00 00 00 00 00 80 04 02 00 80 6D")


def crc8(data):
    """Polynomial long division, independent of the firmware's bit loop."""
    remainder = int.from_bytes(data, "big") << 8
    while remainder.bit_length() > 8:
        remainder ^= 0x107 << (remainder.bit_length() - 9)
    return remainder


def frame(kind, payload):
    return (b"\r\n@PD28" + kind + b":" + payload.hex().upper().encode() +
            f"*{crc8(kind + payload):02X}\r\n".encode())


class Machine:
    """Only instructions emitted by pd_trace.asm and the two original tails."""

    def __init__(self, code, *, bank=0, flags=0xE4, ie=0xAF, page=0, stack=0x90,
                 consumer=15, uart_free=0x10, uart_status=0, block_after=None):
        self.code = code
        self.idata = bytearray((13 * index + 0x41) & 255 for index in range(256))
        self.sfr = bytearray((17 * index + 0x25) & 255 for index in range(256))
        self.sfr[0x81] = stack
        self.sfr[0xA8] = ie
        self.sfr[0x93], self.sfr[0x96] = page, 0
        self.sfr[0xD0] = (flags & ~0x18) | (bank << 3)
        self.accumulator = 0x96
        self.dptr = 0xBEEF
        self.sfr[0xF0] = 0x37
        # Both hooks are entered with an existing caller frame. The RX tail
        # does not consume it; the Identity tail returns through it.
        self.idata[stack - 1:stack + 1] = b"\xff\xff"
        self.initial_sp = stack
        self.max_sp = stack
        self.uart = bytearray()
        self.reads = Counter()
        self.events = []
        self.steps = 0
        self.uart_free, self.uart_status, self.block_after = uart_free, uart_status, block_after
        self.memory = {0x0AED: consumer, 0x0AD6: 0, 0xE403: 22, 0xE41C: 0xA4}
        self.memory.update({0xE420 + index: value for index, value in enumerate(TX)})
        self.memory.update({0xE440 + 0x20 * consumer + index: value for index, value in enumerate(RX)})

    def direct(self, address):
        return (self.idata if address < 128 else self.sfr)[address]

    def store(self, address, value):
        (self.idata if address < 128 else self.sfr)[address] = value & 255

    def reg(self, index):
        return ((self.sfr[0xD0] >> 3) & 3) * 8 + index

    @property
    def accumulator(self):
        return self.sfr[0xE0]

    @accumulator.setter
    def accumulator(self, value):
        self.sfr[0xE0] = value & 255
        self.parity()

    def parity(self):
        self.sfr[0xD0] = (self.sfr[0xD0] & 0xFE) | (self.sfr[0xE0].bit_count() & 1)

    @property
    def dptr(self):
        return (self.sfr[0x83] << 8) | self.sfr[0x82]

    @dptr.setter
    def dptr(self, value):
        self.sfr[0x83], self.sfr[0x82] = value >> 8, value & 255

    def carry(self, value):
        self.sfr[0xD0] = (self.sfr[0xD0] & 0x7F) | (0x80 if value else 0)

    def arithmetic(self, value, *, subtract=False, with_carry=False):
        left = self.accumulator
        carry = int(bool(self.sfr[0xD0] & 0x80)) if with_carry else 0
        total = left - value - carry if subtract else left + value + carry
        result = total & 255
        overflow = ((left ^ value) & (left ^ result) & 0x80 if subtract
                    else ~(left ^ value) & (left ^ result) & 0x80)
        auxiliary = ((left & 15) < (value & 15) + carry if subtract
                     else (left & 15) + (value & 15) + carry > 15)
        self.sfr[0xD0] = ((self.sfr[0xD0] & ~0xC4) |
                          (0x80 if total < 0 or total > 255 else 0) |
                          (0x40 if auxiliary else 0) | (4 if overflow else 0))
        self.accumulator = result

    def push(self, value):
        assert self.sfr[0x81] < 255, "Stack wrapped before its headroom guard"
        self.sfr[0x81] += 1
        self.idata[self.sfr[0x81]] = value
        self.max_sp = max(self.max_sp, self.sfr[0x81])

    def pop(self):
        value = self.idata[self.sfr[0x81]]
        self.sfr[0x81] -= 1
        return value

    def read_xdata(self):
        assert self.sfr[0x93] == 0, "MMIO was accessed through a nonzero page"
        address = self.dptr
        self.reads[address] += 1
        if address == 0xC006:
            value = 0 if self.block_after is not None and len(self.uart) >= self.block_after else self.uart_free
        elif address == 0xC00E:
            value = self.uart_status
        else:
            assert address in self.memory, f"Unreviewed MMIO read {address:04X}"
            value = self.memory[address]
        self.events.append(("read", address, value))
        return value

    def run(self, entry):
        self.pc = entry
        for self.steps in range(300000):
            if self.pc in (0xFFFF, 0x8703):
                return self.pc
            site, opcode = self.pc, self.code[self.pc]
            self.pc += 1

            def byte():
                value = self.code[self.pc]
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
                self.pc = target
            elif opcode == 0x22:
                self.pc = (self.pop() << 8) | self.pop()
            elif opcode in (0xC0, 0xD0):
                operand = byte()
                if opcode == 0xC0:
                    self.push(self.direct(operand))
                else:
                    self.store(operand, self.pop())
            elif opcode == 0xC2:
                bit = byte()
                assert bit == 0xAF
                self.sfr[0xA8] &= 0x7F
            elif opcode in (0xC3, 0xD3):
                self.carry(opcode == 0xD3)
            elif opcode == 0x75:
                target, value = byte(), byte()
                self.store(target, value)
            elif opcode == 0x90:
                self.dptr = address()
            elif opcode == 0xE5:
                self.accumulator = self.direct(byte())
            elif opcode == 0xE0:
                self.accumulator = self.read_xdata()
            elif opcode == 0xF0:
                assert self.dptr == 0xC001, f"Unexpected MMIO write {self.dptr:04X}"
                assert self.sfr[0x93] == 0 and not self.sfr[0xA8] & 0x80
                self.uart.append(self.accumulator)
                self.events.append(("write", self.dptr, self.accumulator))
            elif opcode == 0x74:
                self.accumulator = byte()
            elif opcode in (0x54, 0x64):
                value = byte()
                self.accumulator = self.accumulator & value if opcode == 0x54 else self.accumulator ^ value
            elif 0x68 <= opcode <= 0x6F:
                self.accumulator ^= self.idata[self.reg(opcode & 7)]
            elif opcode == 0x94:
                self.arithmetic(byte(), subtract=True, with_carry=True)
            elif opcode in (0x24, 0x34):
                self.arithmetic(byte(), with_carry=opcode == 0x34)
            elif opcode == 0x25:
                self.arithmetic(self.direct(byte()))
            elif opcode == 0xA4:
                product = self.accumulator * self.sfr[0xF0]
                self.accumulator = product & 255
                self.sfr[0xF0] = product >> 8
                self.sfr[0xD0] = (self.sfr[0xD0] & ~0x84) | (4 if product > 255 else 0)
            elif opcode == 0xE4:
                self.accumulator = 0
            elif opcode == 0xA3:
                self.dptr = (self.dptr + 1) & 65535
            elif opcode == 0xC4:
                self.accumulator = (self.accumulator << 4) | (self.accumulator >> 4)
            elif 0x78 <= opcode <= 0x7F:
                self.idata[self.reg(opcode & 7)] = byte()
            elif 0x88 <= opcode <= 0x8F:
                self.store(byte(), self.idata[self.reg(opcode & 7)])
            elif 0xA8 <= opcode <= 0xAF:
                self.idata[self.reg(opcode & 7)] = self.direct(byte())
            elif 0xE8 <= opcode <= 0xEF:
                self.accumulator = self.idata[self.reg(opcode & 7)]
            elif 0xF8 <= opcode <= 0xFF:
                self.idata[self.reg(opcode & 7)] = self.accumulator
            elif opcode == 0xB4:
                value, offset = byte(), byte()
                self.carry(self.accumulator < value)
                if self.accumulator != value:
                    self.pc += relative(offset)
            elif 0xD8 <= opcode <= 0xDF:
                offset = byte()
                target = self.reg(opcode & 7)
                self.idata[target] = (self.idata[target] - 1) & 255
                if self.idata[target]:
                    self.pc += relative(offset)
            elif opcode in (0x40, 0x50, 0x60, 0x70, 0x80):
                offset = byte()
                condition = {0x40: bool(self.sfr[0xD0] & 0x80),
                             0x50: not self.sfr[0xD0] & 0x80,
                             0x60: self.accumulator == 0, 0x70: self.accumulator != 0,
                             0x80: True}[opcode]
                if condition:
                    self.pc += relative(offset)
            elif opcode == 0x20:
                bit, offset = byte(), byte()
                assert bit == 0xE7
                if self.accumulator & 0x80:
                    self.pc += relative(offset)
            else:
                raise AssertionError(f"Unsupported opcode {opcode:02X} at {site:04X}")
            self.parity()
        raise AssertionError("Trace helper exceeded its instruction bound")


class PdTraceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = fixtures.SOURCE.read_bytes()
        cls.original = cls.source[4:-6]
        cls.helper = builder.load_ihex(ROOT / "build-pd-trace/pd_trace.ihx")
        cls.image = builder.build_trace(cls.source, cls.helper)
        cls.code = cls.image[4:-6]

    def check_state(self, actual, baseline):
        self.assertEqual(actual.sfr, baseline.sfr)
        self.assertEqual(actual.idata[:actual.initial_sp + 1], baseline.idata[:baseline.initial_sp + 1])
        self.assertEqual(actual.memory, baseline.memory)

    def execute_pair(self, entry, **settings):
        baseline, actual = Machine(self.original, **settings), Machine(self.code, **settings)
        self.assertEqual(actual.run(entry), baseline.run(entry))
        self.check_state(actual, baseline)
        return actual

    def test_builder_retains_layout_and_original_code_outside_reviewed_windows(self):
        self.assertEqual(len(self.image), len(self.source))
        self.assertEqual(hashlib.sha256(self.image).hexdigest(),
                         "6b58c413f6749cd07465dcb755afa8d82bc1b923a900e84e0bedce8ae17a4cc2")
        self.assertEqual(fixtures.wrap(self.code), self.image)
        self.assertEqual(self.code[0xE172:0xE175], bytes.fromhex("02 E9 00"))
        self.assertEqual(self.code[0x84F2:0x84F5], bytes.fromhex("02 EA 00"))
        self.assertEqual(self.code[0x4CB4], 0x28)
        allowed = {0x2048, 0x4CB4, 0x51A3, 0x51A4} | set(range(0xE172, 0xE175)) | set(range(0x84F2, 0x84F5)) | set(range(0xE900, 0xEC20))
        self.assertTrue({index for index, pair in enumerate(zip(self.original, self.code))
                         if pair[0] != pair[1]} <= allowed)
        for address, value in self.helper.items():
            self.assertEqual(self.code[address], value)

    def test_actual_assembled_records_crc_and_full_register_restoration(self):
        self.assertEqual(crc8(b"123456789"), 0xF4)
        for entry, kind in ((0xE172, b"I"), (0x84F2, b"E")):
            for bank in range(4):
                for index, ie in enumerate((0x15, 0x80, 0xAF)):
                    with self.subTest(entry=hex(entry), bank=bank, ie=ie):
                        actual = self.execute_pair(entry, bank=bank, flags=(0, 0xE4, 0x82)[index],
                                                   ie=ie, consumer=(0, 7, 15)[(bank + index) % 3])
                        payload = bytes([22, 0xA4]) + RX + TX if kind == b"I" else RX + bytes([22]) + TX[:2] + bytes([0xA4, 0])
                        self.assertEqual(bytes(actual.uart), frame(kind, payload))
                        self.assertEqual(len(actual.uart), 74 if kind == b"I" else 36)
                        self.assertLess(actual.max_sp, 0xD0)
                        self.assertGreater(actual.max_sp, 0x90)

    def test_nonzero_page_skips_all_mmio_and_restores_every_bank(self):
        for entry in (0xE172, 0x84F2):
            for bank in range(4):
                for page in (1, 0x80):
                    with self.subTest(entry=hex(entry), bank=bank, page=page):
                        actual = self.execute_pair(entry, bank=bank, page=page)
                        self.assertEqual(actual.events, [])

    def test_stack_guard_skips_records_and_returns_original_state(self):
        for entry in (0xE172, 0x84F2):
            for stack in (0xCD, 0xF0, 0xF9, 0xFC):
                with self.subTest(entry=hex(entry), stack=stack):
                    actual = self.execute_pair(entry, stack=stack, bank=3)
                    self.assertEqual(actual.events, [])
                    self.assertEqual(actual.max_sp, stack + 3)
            actual = self.execute_pair(entry, stack=0xCC)
            self.assertTrue(actual.uart.endswith(b"\r\n"))
            self.assertLess(actual.max_sp, 0xF0)

    def test_both_uart_idle_predicates_timeout_after_exactly_8192_polls(self):
        for entry in (0xE172, 0x84F2):
            for free, status in ((0x0F, 0), (0x10, 1)):
                with self.subTest(entry=hex(entry), free=free, status=status):
                    actual = self.execute_pair(entry, uart_free=free, uart_status=status)
                    self.assertEqual(actual.uart, b"")
                    self.assertEqual(actual.reads[0xC006], 8192)
                    self.assertEqual(actual.reads[0xC00E], 8192 if free == 0x10 else 0)
                    self.assertLess(actual.steps, 150000)

    def test_uart_failure_mid_record_leaves_a_truncated_frame_and_restores_state(self):
        for entry, kind in ((0xE172, b"I"), (0x84F2, b"E")):
            with self.subTest(entry=hex(entry)):
                actual = self.execute_pair(entry, bank=2, ie=0x80, block_after=10)
                payload = bytes([22, 0xA4]) + RX + TX if kind == b"I" else RX + bytes([22]) + TX[:2] + bytes([0xA4, 0])
                self.assertEqual(actual.uart, frame(kind, payload)[:10])
                self.assertNotIn(b"*", actual.uart)

    def test_nonidentity_messages_never_touch_uart(self):
        for offset, value in ((0, 0x88), (1, 0xD0), (1, 0), (2, 0x42), (4, 1), (5, 0xFE)):
            with self.subTest(offset=offset, value=value):
                baseline, actual = Machine(self.original), Machine(self.code)
                baseline.memory[0xE420 + offset] = actual.memory[0xE420 + offset] = value
                self.assertEqual(actual.run(0xE172), baseline.run(0xE172))
                self.check_state(actual, baseline)
                self.assertEqual(actual.uart, b"")
                self.assertEqual(actual.reads[0xC006], 0)

    def test_helper_and_source_tampering_are_refused(self):
        altered = dict(self.helper)
        altered[0xE900] ^= 1
        with self.assertRaisesRegex(ValueError, "Helper SHA-256"):
            builder.build_trace(self.source, altered)
        for helper in ({0xE8FF: 0}, {0xEC20: 0}, {0xE900: 256}):
            with self.assertRaises(ValueError):
                builder.build_trace(self.source, helper)
        with self.assertRaisesRegex(ValueError, "SHA-256"):
            builder.build_trace(self.image, self.helper)

    def test_ihex_checksum_address_overlap_and_eof_guards(self):
        text = (ROOT / "build-pd-trace/pd_trace.ihx").read_text()
        lines = text.splitlines()
        invalid = ["\n".join([lines[0][:-2] + "00", *lines[1:]]),
                   "\n".join([lines[0], *lines]), "\n".join(lines[:-1]),
                   text + lines[0] + "\n", ":020000040001F9\n:00000001FF\n"]
        with tempfile.TemporaryDirectory(prefix="pd-trace-ihex-") as directory:
            path = Path(directory) / "helper.ihx"
            for index, data in enumerate(invalid):
                path.write_text(data)
                with self.subTest(index=index), self.assertRaises(ValueError):
                    builder.load_ihex(path)


if __name__ == "__main__":
    unittest.main()
