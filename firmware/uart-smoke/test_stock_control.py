"""Check the stock control image against vendor bytes without hardware."""

import hashlib
from pathlib import Path
import struct
import unittest
from unittest.mock import patch
import zlib

import build_stock_control as builder


SOURCE = (Path(__file__).resolve().parents[2] /
          "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin")
CONTROL_SHA256 = "8f2458e3faf12a5c4bb151afebb7994ef2386e8bcec80d8ab4a11482ced5db7c"


def independent_wrapper(body):
    return (struct.pack("<I", len(body)) + body + b"\xa5" +
            bytes([sum(body) % 256]) + struct.pack("<I", zlib.crc32(body)))


class ByteOracle:
    """Execute the small reviewed 8051 routines, including the real RET frame."""

    def __init__(self, body, seed):
        self.body = body
        self.idata = bytearray((73 * index + seed) & 255 for index in range(256))
        self.sfr = bytearray((151 * index + seed) & 255 for index in range(256))
        self.memory = {0xc004: seed, 0xc007: (73 * seed + 19) & 255,
                       0xca2e: (151 * seed + 79) & 255}
        self.trace = []
        self.sfr[0x81] = 0x74
        self.idata[0x73], self.idata[0x74] = 0x34, 0x12
        self.set_accumulator(self.sfr[0xe0])
        self.max_sp = 0x74

    def set_accumulator(self, value):
        self.sfr[0xe0] = value
        self.sfr[0xd0] = (self.sfr[0xd0] & 0xfe) | (value.bit_count() & 1)

    @property
    def dptr(self):
        return (self.sfr[0x83] << 8) | self.sfr[0x82]

    @dptr.setter
    def dptr(self, value):
        self.sfr[0x83], self.sfr[0x82] = value >> 8, value & 255

    def pop(self):
        value = self.idata[self.sfr[0x81]]
        self.sfr[0x81] -= 1
        return value

    def run(self, entry, stop=None):
        pc = entry
        for _ in range(40):
            if pc == stop:
                return pc
            site, opcode = pc, self.body[pc]
            pc += 1
            if opcode == 0x90:
                self.dptr = int.from_bytes(self.body[pc:pc + 2], "big")
                pc += 2
            elif opcode == 0xe0:
                value = self.memory.get(self.dptr, 0)
                self.trace.append(("read", self.dptr, value))
                self.set_accumulator(value)
            elif opcode == 0xf0:
                self.memory[self.dptr] = self.sfr[0xe0]
                self.trace.append(("write", self.dptr, self.sfr[0xe0]))
            elif opcode in (0x54, 0x44):
                value = self.body[pc]
                pc += 1
                self.set_accumulator(self.sfr[0xe0] & value if opcode == 0x54
                                     else self.sfr[0xe0] | value)
            elif opcode == 0x74:
                self.set_accumulator(self.body[pc])
                pc += 1
            elif opcode == 0x02:
                pc = int.from_bytes(self.body[pc:pc + 2], "big")
            elif opcode == 0xa3:
                self.dptr = (self.dptr + 1) & 65535
            elif opcode == 0xe4:
                self.set_accumulator(0)
            elif opcode == 0x22:
                return (self.pop() << 8) | self.pop()
            else:
                raise AssertionError(f"Unsupported instruction {opcode:02x} at {site:04x}")
            self.max_sp = max(self.max_sp, self.sfr[0x81])
        raise AssertionError("The reviewed routine exceeded its instruction bound")


class StockControlTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = SOURCE.read_bytes()
        cls.original = cls.source[4:-6]
        cls.control = builder.build_control(cls.source)
        cls.patched = cls.control[4:-6]

    def test_known_image_wrapper_hash_and_only_reviewed_windows_change(self):
        self.assertEqual(hashlib.sha256(self.source).hexdigest(), builder.SOURCE_SHA256)
        self.assertEqual(hashlib.sha256(self.control).hexdigest(), CONTROL_SHA256)
        self.assertEqual(len(self.source), 98016)
        self.assertEqual(len(self.control), len(self.source))
        self.assertEqual(struct.unpack_from("<I", self.control)[0], 98006)
        self.assertEqual(independent_wrapper(self.original), self.source)
        self.assertEqual(independent_wrapper(self.patched), self.control)
        allowed = set(range(0xe4e1, 0xe4fb)) | {0x4cb4}
        changed = {index for index, pair in enumerate(zip(self.original, self.patched))
                   if pair[0] != pair[1]}
        self.assertTrue(changed <= allowed)
        self.assertIn(0x4cb4, changed)
        self.assertTrue(changed - {0x4cb4})
        self.assertEqual(self.patched[0xe4e1:0xe4fb], bytes.fromhex(
            "90c004e04402f090c007e054f7f090ca2ee04401f07455025388"))
        self.assertEqual(self.patched[0x5388:0x538d], bytes.fromhex("90c001f022"))
        self.assertEqual(self.patched[:3], self.original[:3])

    def test_original_and_patched_uart_behavior_for_all_register_byte_values(self):
        for seed in range(256):
            with self.subTest(seed=seed):
                original = ByteOracle(self.original, seed)
                patched = ByteOracle(self.patched, seed)
                initial_idata = bytes(patched.idata)
                initial_sfr = bytes(patched.sfr)
                self.assertEqual(original.run(0xe4e1), 0x1234)
                self.assertEqual(patched.run(0xe4e1), 0x1234)
                self.assertEqual(len(original.trace), 6)
                self.assertEqual(patched.trace, original.trace + [("write", 0xc001, 0x55)])
                self.assertEqual(patched.memory, original.memory | {0xc001: 0x55})
                # This includes all four register banks and the untouched
                # caller return bytes; tail-jumping adds no stack frame.
                self.assertEqual(bytes(original.idata), initial_idata)
                self.assertEqual(bytes(patched.idata), initial_idata)
                self.assertEqual(original.sfr[0x81], 0x72)
                self.assertEqual(patched.sfr[0x81], 0x72)
                self.assertEqual(patched.max_sp, 0x74)
                for address in range(256):
                    if address not in (0x81, 0x82, 0x83, 0xd0, 0xe0):
                        self.assertEqual(patched.sfr[address], initial_sfr[address])
                # Parity follows the deliberately changed accumulator. Carry
                # and every other PSW bit retain the caller's value.
                self.assertEqual(patched.sfr[0xd0] & 0xfe, initial_sfr[0xd0] & 0xfe)
                self.assertEqual(original.sfr[0xd0] & 0xfe, initial_sfr[0xd0] & 0xfe)
                self.assertEqual(patched.sfr[0xe0], 0x55)
                self.assertEqual(patched.dptr, 0xc001)

    def test_actual_version_writer_changes_only_first_version_byte(self):
        original, patched = ByteOracle(self.original, 255), ByteOracle(self.patched, 255)
        self.assertEqual(original.run(0x4cb0, stop=0x4cc5), 0x4cc5)
        self.assertEqual(patched.run(0x4cb0, stop=0x4cc5), 0x4cc5)
        self.assertEqual(original.trace[0], ("write", 0x07f0, 0x24))
        self.assertEqual(patched.trace[0], ("write", 0x07f0, 0x25))
        self.assertEqual(patched.trace[1:], original.trace[1:])
        self.assertEqual(bytes(patched.memory[a] for a in range(0x07f0, 0x07f6)),
                         bytes.fromhex("25 01 29 00 00 00"))

    def test_unreviewed_source_is_refused(self):
        candidates = [b"", self.source[:-1], self.source + b"\x00"]
        for offset in (0, 100, 4 + 0xe4e1, len(self.source) - 1):
            candidate = bytearray(self.source)
            candidate[offset] ^= 1
            candidates.append(bytes(candidate))
        for candidate in candidates:
            with self.subTest(size=len(candidate)), self.assertRaisesRegex(ValueError, "SHA-256"):
                builder.build_control(candidate)

    def test_wrapper_validation_is_independent_of_the_source_hash_guard(self):
        for offset in (0, -1):
            bad = bytearray(self.source)
            bad[offset] ^= 1
            bad = bytes(bad)
            with self.subTest(offset=offset), \
                    patch.object(builder, "SOURCE_SHA256", hashlib.sha256(bad).hexdigest()), \
                    self.assertRaisesRegex(ValueError, "length or integrity wrapper"):
                builder.build_control(bad)

    def test_each_reviewed_instruction_window_is_checked(self):
        for offset in (0xe4e1, 0x5388, 0x4b81, 0x04b2, 0x4cb0):
            bad_body = bytearray(self.original)
            bad_body[offset] ^= 1
            bad = independent_wrapper(bad_body)
            with self.subTest(offset=hex(offset)), \
                    patch.object(builder, "SOURCE_SHA256", hashlib.sha256(bad).hexdigest()), \
                    self.assertRaisesRegex(ValueError, f"0x{offset:04X}"):
                builder.build_control(bad)

    def test_changed_patch_length_is_refused(self):
        with patch.object(builder, "PATCHED_UART", builder.PATCHED_UART[:-1]), \
                self.assertRaisesRegex(ValueError, "original function length"):
            builder.build_control(self.source)


if __name__ == "__main__":
    unittest.main()
