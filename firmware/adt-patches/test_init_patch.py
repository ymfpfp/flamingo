"""Compare the optional initialization branch with the original 8051 bytes."""

import hashlib
from itertools import product
import unittest
from unittest.mock import patch

import build_hddpc_patch as builder
import test_hddpc_patch as fixtures


INIT_SHA256 = "d6442f1893b9d38b73ca76161b585731e6d27277fb48ae0104c0fcf496d4b360"


class GateOracle(fixtures.ByteOracle):
    """Execute 2034..209A; record 04DA as an unrecovered callee boundary.

    The boundary records its input state and models only the call/return
    frame. Its real instructions and hardware effects are outside this test.
    Timer controls are sampled register values, not a simulated running timer.
    """

    def __init__(self, body, values):
        super().__init__(body, 0x55)
        self.memory.update(values)
        self.sfr[0x81] = 0x72
        self.reads, self.writes, self.calls = [], [], []
        self.callee_cpu_states = []

    def run_gate(self):
        pc = 0x2034
        for _ in range(100):
            if pc in (0x209b, 0x20c5):
                return pc
            site, opcode = pc, self.body[pc]
            pc += 1
            if opcode == 0x90:
                self.dptr = int.from_bytes(self.body[pc:pc + 2], "big")
                pc += 2
            elif opcode == 0xe0:
                self.accumulator = self.memory[self.dptr]
                self.reads.append((self.dptr, self.accumulator))
            elif opcode == 0xf0:
                self.memory[self.dptr] = self.accumulator
                self.writes.append((self.dptr, self.accumulator))
            elif opcode == 0x74:
                self.accumulator = self.body[pc]
                pc += 1
            elif opcode == 0xe4:
                self.accumulator = 0
            elif opcode == 0x64:
                self.accumulator ^= self.body[pc]
                pc += 1
            elif opcode == 0x02:
                pc = int.from_bytes(self.body[pc:pc + 2], "big")
            elif opcode in (0x60, 0x70, 0x80):
                offset = self.body[pc]
                pc += 1
                if opcode == 0x80 or ((self.accumulator == 0) == (opcode == 0x60)):
                    pc += offset if offset < 128 else offset - 256
            elif opcode == 0x20:
                bit, offset = self.body[pc:pc + 2]
                pc += 2
                assert 0xe0 <= bit <= 0xe7
                if self.accumulator & (1 << (bit & 7)):
                    pc += offset if offset < 128 else offset - 256
            elif opcode == 0x12:
                target = int.from_bytes(self.body[pc:pc + 2], "big")
                pc += 2
                assert target == 0x04da, f"Unreviewed callee {target:04X}"
                self.push(pc & 255)
                self.push(pc >> 8)
                self.calls.append((target, dict(self.memory)))
                self.callee_cpu_states.append((self.accumulator, self.dptr, self.sfr[0x81]))
                self.assert_return = (self.pop() << 8) | self.pop()
                assert self.assert_return == pc
            else:
                raise AssertionError(f"Unsupported opcode {opcode:02X} at {site:04X}")
        raise AssertionError("The initialization gate exceeded its instruction bound")


class InitializationPatchTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = fixtures.SOURCE.read_bytes()
        cls.original = cls.source[4:-6]
        cls.image = builder.build_patch(cls.source, initialize=True)
        cls.patched = cls.image[4:-6]

    def test_four_byte_change_wrapper_hash_and_default_profile_regression(self):
        self.assertEqual(hashlib.sha256(self.image).hexdigest(), INIT_SHA256)
        self.assertEqual(len(self.image), 98016)
        self.assertEqual(fixtures.wrap(self.patched), self.image)
        self.assertEqual({index for index, pair in enumerate(zip(self.original, self.patched))
                          if pair[0] != pair[1]}, {0x2048, 0x4cb4, 0x51a3, 0x51a4})
        self.assertEqual(self.original[0x2047:0x2049], bytes.fromhex("70 08"))
        self.assertEqual(self.patched[0x2047:0x2049], bytes.fromhex("70 00"))
        self.assertEqual(self.patched[0x2049:0x2051], self.original[0x2049:0x2051])
        self.assertEqual(self.patched[0x2075:0x209b], self.original[0x2075:0x209b])
        for start, end in ((0xe255, 0xe271), (0xe725, 0xe736), (0xe02e, 0xe058),
                           (0xe4fb, 0xe515), (0x03ea, 0x03ef)):
            self.assertEqual(self.patched[start:end], self.original[start:end])
        self.assertEqual(hashlib.sha256(builder.build_patch(self.source)).hexdigest(), fixtures.PATCH_SHA256)

    def test_request_phase_override_mode_and_timer_matrix(self):
        cases = 0
        for request, phase, override, mode, timer in product((0, 1), (0, 1, 2),
                                                           (0, 1, 0x80), (0, 4, 0x85), (0, 1)):
            with self.subTest(request=request, phase=phase, override=override, mode=mode, timer=timer):
                values = {0x0b27: request, 0x0a89: phase, 0x0b2d: override,
                          0x0a2a: mode, 0x0b8a: 0x55, 0x0002: 0xa5, 0xcc5d: timer,
                          0x0b62: 1, 0xb432: 7, 0xe765: 0}
                original = GateOracle(self.original, values)
                patched = GateOracle(self.patched, values)
                old_exit, new_exit = original.run_gate(), patched.run_gate()
                changed_actions = bool(request and phase == 0 and override and mode == 4)
                extra_mode_read = bool(request and phase == 0 and override)
                if changed_actions:
                    self.assertEqual(original.writes, [(0x0a89, 2)])
                    expected = [(0x0a89, 1), (0x0b8a, 0), (0x0002, 0xff)]
                    if timer == 0:
                        expected.extend(((0xcc5d, 4), (0xcc5d, 1)))
                    self.assertEqual(patched.writes, expected)
                    self.assertEqual(original.calls, [])
                    self.assertEqual(len(patched.calls), 1)
                    target, boundary = patched.calls[0]
                    self.assertEqual(target, 0x04da)
                    self.assertEqual(patched.callee_cpu_states, [(0xff, 0x0002, 0x74)])
                    self.assertEqual((boundary[0x0a89], boundary[0x0b8a], boundary[0x0002]),
                                     (1, 0, 0xff))
                    self.assertEqual(patched.memory[0x0a89], 1)
                else:
                    self.assertEqual(patched.writes, original.writes)
                    self.assertEqual(patched.calls, original.calls)
                    self.assertEqual(patched.memory, original.memory)
                    self.assertEqual(patched.sfr, original.sfr)
                    self.assertEqual(patched.idata, original.idata)
                    expected_reads = list(original.reads)
                    if extra_mode_read:
                        expected_reads.insert(3, (0x0a2a, mode))
                    self.assertEqual(patched.reads, expected_reads)
                self.assertEqual(new_exit, old_exit)
                self.assertEqual(patched.sfr[0x81], 0x72)
                self.assertEqual([patched.memory[a] for a in (0x0b62, 0xb432, 0xe765)], [1, 7, 0])
                self.assertTrue(all(a not in (0x0b62, 0xb432, 0xe765) for a, _ in patched.writes))
                cases += 1
        self.assertEqual(cases, 108)

    def test_actual_version_writer_reports_27(self):
        machine = fixtures.ByteOracle(self.patched, 255)
        machine.run(0x4cb0, stop=0x4cc5)
        self.assertEqual(bytes(machine.memory[a] for a in range(0x07f0, 0x07f6)),
                         bytes.fromhex("27 01 29 00 00 00"))

    def test_new_full_gate_guard_refuses_tampering(self):
        for offset in (0x2034, 0x2048, 0x204f, 0x206a):
            altered = bytearray(self.original)
            altered[offset] ^= 1
            source = fixtures.wrap(altered)
            with self.subTest(offset=hex(offset)), \
                    patch.object(builder, "SOURCE_SHA256", hashlib.sha256(source).hexdigest()), \
                    self.assertRaisesRegex(ValueError, "0x2034"):
                builder.build_patch(source, initialize=True)

    def test_initialization_instruction_length_and_exact_change_set_are_guarded(self):
        with patch.object(builder, "PATCHED_INITIALIZATION_BRANCH", b"\x70"), \
                self.assertRaisesRegex(ValueError, "original instruction length"):
            builder.build_patch(self.source, initialize=True)
        for replacement in (bytes.fromhex("70 08"), bytes.fromhex("60 00")):
            with self.subTest(replacement=replacement.hex()), \
                    patch.object(builder, "PATCHED_INITIALIZATION_BRANCH", replacement), \
                    self.assertRaisesRegex(ValueError, "exactly the four"):
                builder.build_patch(self.source, initialize=True)

    def test_initialize_does_not_accept_unreviewed_or_already_patched_input(self):
        for source in (b"", self.source[:-1], builder.build_patch(self.source), self.image):
            with self.subTest(size=len(source)), self.assertRaisesRegex(ValueError, "SHA-256"):
                builder.build_patch(source, initialize=True)


if __name__ == "__main__":
    unittest.main()
