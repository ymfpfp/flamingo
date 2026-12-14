"""Verify the reviewed HDDPC binary patch against actual vendor instructions."""

import hashlib
from pathlib import Path
import struct
import unittest
from unittest.mock import patch
import zlib

import build_hddpc_patch as builder


SOURCE = (Path(__file__).resolve().parents[2] /
          "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin")
PATCH_SHA256 = "a8642e573f68f6ff3ae03d30c8b729d6c03fbc520b43c16546fada0d746ae28b"
GPIO_REGISTERS = (0xc65b, 0xc656, 0xc62d, 0xc657, 0xc65c, 0xc632)


def wrap(body):
    return (struct.pack("<I", len(body)) + body + b"\xa5" +
            bytes([sum(body) % 256]) + struct.pack("<I", zlib.crc32(body)))


class ByteOracle:
    """A bounded 8051 interpreter for these original routines, including RET."""

    def __init__(self, body, seed):
        self.body = body
        self.idata = bytearray((73 * index + seed) & 255 for index in range(256))
        self.sfr = bytearray((151 * index + seed) & 255 for index in range(256))
        self.sfr[0x93] = 0
        self.memory = {address: (seed * (2 * index + 1) + 19 * index) & 255
                       for index, address in enumerate(GPIO_REGISTERS)}
        self.memory[0x09a4] = 0
        self.trace = []
        self.max_sp = 0

    @property
    def accumulator(self):
        return self.sfr[0xe0]

    @accumulator.setter
    def accumulator(self, value):
        self.sfr[0xe0] = value
        self.sfr[0xd0] = (self.sfr[0xd0] & 0xfe) | (value.bit_count() & 1)

    @property
    def dptr(self):
        return (self.sfr[0x83] << 8) | self.sfr[0x82]

    @dptr.setter
    def dptr(self, value):
        self.sfr[0x83], self.sfr[0x82] = value >> 8, value & 255

    def push(self, value):
        self.sfr[0x81] += 1
        self.idata[self.sfr[0x81]] = value
        self.max_sp = max(self.max_sp, self.sfr[0x81])

    def pop(self):
        value = self.idata[self.sfr[0x81]]
        self.sfr[0x81] -= 1
        return value

    def run(self, entry, stop=None):
        self.sfr[0x81] = 0x72
        self.push(0xff)
        self.push(0xff)
        pc = entry
        for _ in range(100):
            if pc == stop or pc == 0xffff:
                return pc
            site, opcode = pc, self.body[pc]
            pc += 1
            if opcode == 0x90:
                self.dptr = int.from_bytes(self.body[pc:pc + 2], "big")
                pc += 2
            elif opcode == 0xe0:
                value = self.memory.get(self.dptr, 0)
                self.trace.append(("read", self.dptr, value))
                self.accumulator = value
            elif opcode == 0xf0:
                self.memory[self.dptr] = self.accumulator
                self.trace.append(("write", self.dptr, self.accumulator))
            elif opcode in (0x54, 0x44):
                value = self.body[pc]
                pc += 1
                self.accumulator = (self.accumulator & value if opcode == 0x54
                                    else self.accumulator | value)
            elif opcode == 0x74:
                self.accumulator = self.body[pc]
                pc += 1
            elif opcode == 0xe4:
                self.accumulator = 0
            elif opcode == 0xa3:
                self.dptr = (self.dptr + 1) & 65535
            elif opcode == 0x12:
                target = int.from_bytes(self.body[pc:pc + 2], "big")
                pc += 2
                self.push(pc & 255)
                self.push(pc >> 8)
                pc = target
            elif opcode == 0x22:
                pc = (self.pop() << 8) | self.pop()
            elif opcode == 0x20:
                bit, offset = self.body[pc:pc + 2]
                pc += 2
                assert 0xe0 <= bit <= 0xe7
                if self.accumulator & (1 << (bit & 7)):
                    pc += offset if offset < 128 else offset - 256
            else:
                raise AssertionError(f"Unsupported opcode {opcode:02X} at {site:04X}")
        raise AssertionError("The reviewed routine exceeded its instruction bound")


class HddpcPatchTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = SOURCE.read_bytes()
        cls.original = cls.source[4:-6]
        cls.image = builder.build_patch(cls.source)
        cls.patched = cls.image[4:-6]

    def test_known_hash_wrapper_layout_and_exactly_three_changed_body_bytes(self):
        self.assertEqual(hashlib.sha256(self.source).hexdigest(), builder.SOURCE_SHA256)
        self.assertEqual(hashlib.sha256(self.image).hexdigest(), PATCH_SHA256)
        self.assertEqual((len(self.image), len(self.patched)), (98016, 98006))
        self.assertEqual(wrap(self.original), self.source)
        self.assertEqual(wrap(self.patched), self.image)
        changed = {offset for offset, pair in enumerate(zip(self.original, self.patched))
                   if pair[0] != pair[1]}
        self.assertEqual(changed, {0x51a3, 0x51a4, 0x4cb4})
        self.assertEqual(self.original[0x51a3:0x51a5], bytes.fromhex("54 df"))
        self.assertEqual(self.patched[0x51a3:0x51a5], bytes.fromhex("44 20"))
        self.assertEqual(self.patched[0x4cb4], 0x26)
        self.assertEqual(self.patched[:3], self.original[:3])

    def test_complete_initializer_preserves_cpu_and_all_other_effects_for_256_states(self):
        for seed in range(256):
            with self.subTest(seed=seed):
                original = ByteOracle(self.original, seed)
                patched = ByteOracle(self.patched, seed)
                original.run(0x5196)
                patched.run(0x5196)
                self.assertEqual(len(original.trace), 14)
                self.assertEqual(len(patched.trace), 14)
                differences = [index for index, pair in enumerate(zip(original.trace, patched.trace))
                               if pair[0] != pair[1]]
                self.assertEqual(differences, [3])
                self.assertEqual(original.trace[3][:2], ("write", 0xc656))
                self.assertEqual(patched.trace[3][:2], ("write", 0xc656))
                self.assertEqual(original.trace[3][2] ^ patched.trace[3][2], 0x20)
                self.assertEqual(original.memory[0xc656] & 0x20, 0)
                self.assertEqual(patched.memory[0xc656] & 0x20, 0x20)
                self.assertEqual({address for address in original.memory
                                  if original.memory[address] != patched.memory[address]}, {0xc656})
                self.assertEqual(original.idata, patched.idata)
                self.assertEqual(original.sfr, patched.sfr)
                self.assertEqual(original.sfr[0x81], 0x72)
                self.assertEqual(patched.max_sp, 0x74)
                self.assertEqual(patched.dptr, 0xc632)

    def test_actual_version_writer_reports_the_marker_and_preserves_other_bytes(self):
        original, patched = ByteOracle(self.original, 255), ByteOracle(self.patched, 255)
        original.run(0x4cb0, stop=0x4cc5)
        patched.run(0x4cb0, stop=0x4cc5)
        self.assertEqual(original.trace[0], ("write", 0x07f0, 0x24))
        self.assertEqual(patched.trace[0], ("write", 0x07f0, 0x26))
        self.assertEqual(patched.trace[1:], original.trace[1:])
        self.assertEqual(bytes(patched.memory[address] for address in range(0x07f0, 0x07f6)),
                         bytes.fromhex("26 01 29 00 00 00"))

    def test_unchanged_enable_and_shutdown_prefix_still_operate_normally(self):
        for start, end in ((0xe02e, 0xe058), (0xe4fb, 0xe515), (0xbcb7, 0xbcc5)):
            self.assertEqual(self.patched[start:end], self.original[start:end])
        for seed in range(256):
            with self.subTest(seed=seed):
                original, patched = ByteOracle(self.original, seed), ByteOracle(self.patched, seed)
                original.run(0xe02e)
                patched.run(0xe02e)
                self.assertEqual(original.trace, patched.trace)
                self.assertEqual(original.memory, patched.memory)
                self.assertEqual(original.idata, patched.idata)
                self.assertEqual(original.sfr, patched.sfr)
                self.assertTrue(patched.memory[0xc656] & 0x20)
                before = dict(patched.memory)
                # Stop before E4FB's later timer/cleanup calls. The original
                # shutdown prefix itself clears both output latch bits.
                patched.run(0xe4fb, stop=0xe507)
                self.assertEqual(patched.memory[0xc656], before[0xc656] & 0xdf)
                self.assertEqual(patched.memory[0xc657], before[0xc657] & 0xfb)

    def test_later_enable_observes_the_changed_latch_and_skips_its_dirty_flag(self):
        original, patched = ByteOracle(self.original, 0), ByteOracle(self.patched, 0)
        original.run(0x5196)
        patched.run(0x5196)
        original.run(0xe02e)
        patched.run(0xe02e)
        self.assertEqual(original.memory[0x09a4], 1)
        self.assertEqual(patched.memory[0x09a4], 0)
        self.assertEqual(original.memory[0xc656], patched.memory[0xc656])

    def test_unreviewed_or_already_patched_sources_are_refused(self):
        candidates = [b"", self.source[:-1], self.source + b"\x00", self.image]
        for offset in (0, 100, 4 + 0x5196, len(self.source) - 1):
            altered = bytearray(self.source)
            altered[offset] ^= 1
            candidates.append(bytes(altered))
        for candidate in candidates:
            with self.subTest(size=len(candidate)), self.assertRaisesRegex(ValueError, "SHA-256"):
                builder.build_patch(candidate)

    def test_wrapper_validation_is_separate_from_the_pinned_source_hash(self):
        for offset in (0, -1):
            altered = bytearray(self.source)
            altered[offset] ^= 1
            altered = bytes(altered)
            with self.subTest(offset=offset), \
                    patch.object(builder, "SOURCE_SHA256", hashlib.sha256(altered).hexdigest()), \
                    self.assertRaisesRegex(ValueError, "length or integrity wrapper"):
                builder.build_patch(altered)

    def test_every_reviewed_instruction_window_has_an_independent_guard(self):
        for offset in (0x5196, 0x4cb0, 0x1ff2, 0x4b87, 0xe4fb):
            altered = bytearray(self.original)
            altered[offset] ^= 1
            image = wrap(altered)
            with self.subTest(offset=hex(offset)), \
                    patch.object(builder, "SOURCE_SHA256", hashlib.sha256(image).hexdigest()), \
                    self.assertRaisesRegex(ValueError, f"0x{offset:04X}"):
                builder.build_patch(image)

    def test_patch_length_and_exact_change_set_are_enforced(self):
        with patch.object(builder, "PATCHED_GPIO", builder.PATCHED_GPIO[:-1]), \
                self.assertRaisesRegex(ValueError, "original function length"):
            builder.build_patch(self.source)
        extra_change = bytearray(builder.PATCHED_GPIO)
        extra_change[0] ^= 1
        for candidate in (bytes(extra_change), builder.ORIGINAL_GPIO):
            with self.subTest(candidate=candidate[:3].hex()), \
                    patch.object(builder, "PATCHED_GPIO", candidate), \
                    self.assertRaisesRegex(ValueError, "exactly the three"):
                builder.build_patch(self.source)


if __name__ == "__main__":
    unittest.main()
