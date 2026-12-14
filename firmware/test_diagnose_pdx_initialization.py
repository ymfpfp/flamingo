"""Check the fixed initialization snapshot using fake USB BOT only."""

from contextlib import redirect_stderr, redirect_stdout
import io
import sys
import unittest
from unittest.mock import patch

import diagnose_pdx_usb as diagnostic
import test_diagnose_pdx_usb as fixtures


EXPECTED_READS = (
    (0x07F0, 6), (0xC656, 1), (0x0A29, 2), (0x0A89, 1), (0x0A8A, 1),
    (0x0B27, 7), (0x0B2E, 1), (0x0B30, 3), (0x0B3D, 1), (0x0B62, 1),
    (0x0B8A, 4), (0xCC5D, 1),
    (0xCC1D, 1), (0x0872, 1), (0x09A3, 1), (0x09A7, 1), (0x05B5, 1),
    (0xB432, 1), (0xE765, 1), (0xE795, 1),
)
VERSION_CDB = bytes.fromhex("E4 06 50 07 F0 00")


def read_cdb(address, length):
    return bytes((0xE4, length, 0x50, address >> 8, address & 255, 0))


class InitializationDevice(fixtures.DiagnosticDevice):
    def __init__(self, values=None, statuses=None):
        super().__init__()
        self.values = {0x07F0: bytes.fromhex("26 01 29 00 00 00"), **(values or {})}
        self.statuses = statuses or {}

    def response(self, cdb, count):
        if cdb == diagnostic.REQUEST_SENSE_CDB:
            assert count == 18
            return bytes(18)
        for address, length in EXPECTED_READS:
            if cdb == read_cdb(address, length):
                assert count == length
                return self.values.get(address, bytes(length))
        raise AssertionError(f"Unexpected command in initialization-only mode: {cdb.hex()}")

    def write(self, endpoint, data, timeout):
        packet = bytes(data)
        cdb = packet[15:15 + packet[14]]
        self.status = self.statuses.get(int.from_bytes(cdb[3:5], "big"), 0) if cdb[0] == 0xE4 else 0
        return super().write(endpoint, data, timeout)


class InitializationTests(unittest.TestCase):
    def commands(self, device):
        return [packet[15:15 + packet[14]] for _, packet, _ in device.writes]

    def run_check(self, device, *, verbose=False):
        output = io.StringIO()
        transport = diagnostic.BotTransport(device, 0x02, 0x81)
        with redirect_stdout(output):
            code = diagnostic.run_initialization_check(transport, verbose=verbose)
        return code, output.getvalue()

    def test_fixed_minimal_sequence_and_cli_cleanup_for_all_known_versions(self):
        self.assertEqual(tuple((spec.address, spec.length)
                               for spec in diagnostic.INITIALIZATION_READ_SPECS), EXPECTED_READS)
        for version in (diagnostic.EXPECTED_VERSION, diagnostic.HDDPC_PATCH_VERSION, diagnostic.INIT_PATCH_VERSION):
            with self.subTest(version=version.hex()):
                device = InitializationDevice({0x07F0: version})
                result = fixtures.CommandLineTests().run_main([device], ["--initialization-only", "--verbose"])
                self.assertEqual(result.code, 0, result.err)
                self.assertEqual(self.commands(device), [read_cdb(*spec) for spec in EXPECTED_READS])
                self.assertEqual(device.control_reads, [(0x81, 0x0A, 0, 0, 1, 2000)])
                self.assertEqual(device.detached, [])
                result.utility.release_interface.assert_called_once_with(device, 0)
                result.utility.dispose_resources.assert_called_once_with(device)
                self.assertIn("sequential reads, not an atomic snapshot", result.out)
                self.assertIn("no configuration-table read or readiness request", result.out)
                self.assertIn("clears bit 1 of CC38 and CC3A", result.out)
                self.assertIn("overwrites IDATA 0x6A with 1", result.out)
                if version == diagnostic.INIT_PATCH_VERSION:
                    self.assertIn("known experimental vendor initialization patch", result.out)

    def test_version_mismatch_short_read_and_command_failure_gate_every_other_read(self):
        cases = (
            ({0x07F0: bytes.fromhex("25 01 29 00 00 00")}, {}, [VERSION_CDB]),
            ({0x07F0: bytes.fromhex("28 01 29 00 00 00")}, {}, [VERSION_CDB]),
            ({0x07F0: bytes.fromhex("27 01 29 00 00 01")}, {}, [VERSION_CDB]),
            ({0x07F0: bytes.fromhex("26 01 29 00 00")}, {}, [VERSION_CDB]),
            ({}, {0x07F0: 1}, [VERSION_CDB, diagnostic.REQUEST_SENSE_CDB]),
        )
        for values, statuses, commands in cases:
            with self.subTest(values=values, statuses=statuses):
                device = InitializationDevice(values, statuses)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                self.assertEqual(self.commands(device), commands)
                self.assertNotIn("Initialization snapshot", output)
                self.assertNotIn("Controller-available predicate", output)

    def test_controller_predicate_uses_all_three_exact_firmware_conditions(self):
        cases = ((0, 0xE7, 0x82, True), (0, 0xF5, 0x82, False),
                 (0, 0xE7, 0xFD, False), (0x80, 0xE7, 0x82, False))
        for inhibit, status, ready, expected in cases:
            with self.subTest(inhibit=inhibit, status=status, ready=ready):
                code, output = self.run_check(InitializationDevice({
                    0x0B62: bytes([inhibit]), 0xB432: bytes([status]), 0xE765: bytes([ready]),
                }))
                self.assertEqual(code, 0)
                self.assertIn(f"(B432 & 07) == 07: {'YES' if status & 7 == 7 else 'NO'}.", output)
                self.assertIn(f"E765 bit 1 set: {'YES' if ready & 2 else 'NO'}.", output)
                self.assertIn(f"Controller-available predicate at CPU E255: {'TRUE' if expected else 'FALSE'}", output)
                self.assertIn("do not prove a trained PCIe link", output)
                self.assertNotIn("link is up", output.lower())

    def test_initial_timer_eligibility_uses_request_option_and_configuration_mode(self):
        for version in (diagnostic.EXPECTED_VERSION, diagnostic.HDDPC_PATCH_VERSION):
            for request, option, mode, expected in ((1, 0, 4, True), (0, 0, 4, False),
                                                  (1, 1, 4, False), (1, 0, 3, False)):
                with self.subTest(version=version, request=request, option=option, mode=mode):
                    _, output = self.run_check(InitializationDevice({
                        0x07F0: version,
                        0x0B27: bytes([request, 0x55, 0xAA, 0x80, 0xFF, 0x10, option]),
                        0x0A29: bytes([0xFF, mode]),
                    }))
                    self.assertIn(f"Initial timer-path inputs: {'ELIGIBLE' if expected else 'NOT ELIGIBLE'}", output)
                    self.assertIn("requires 0B27!=0, 0B2D=0, 0A2A=4", output)

    def test_initialization_patch_bypasses_only_the_option_requirement(self):
        for request, option, mode, expected in ((1, 1, 4, True), (1, 0xFF, 4, True),
                                              (1, 0, 4, True), (0, 1, 4, False), (1, 0, 3, False)):
            with self.subTest(request=request, option=option, mode=mode):
                device = InitializationDevice({
                    0x07F0: diagnostic.INIT_PATCH_VERSION,
                    0x0B27: bytes([request, 0, 0, 0, 0, 0, option]),
                    0x0A29: bytes([0x85, mode]), 0x0A89: b"\x02", 0x0B8A: bytes.fromhex("55 00 00 00"),
                    0xCC1D: b"\x00", 0xCC5D: b"\x00",
                })
                code, output = self.run_check(device)
                self.assertEqual(code, 0, output)
                self.assertEqual(self.commands(device), [read_cdb(*spec) for spec in EXPECTED_READS])
                self.assertIn(f"Initial timer-path inputs: {'ELIGIBLE' if expected else 'NOT ELIGIBLE'}", output)
                self.assertIn("version 27 bypasses the 0B2D check", output)
                self.assertIn("Input eligibility does not establish that the timer path ran.", output)

    def test_failed_or_short_inputs_remain_unavailable_without_fabricated_values(self):
        for failures in ({0xB432: b""}, {0xE765: b""}, {0x0B62: b""}, {0x0A29: b"\x04"}):
            with self.subTest(failures=failures):
                device = InitializationDevice(failures)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                self.assertEqual(self.commands(device), [read_cdb(*spec) for spec in EXPECTED_READS])
                self.assertIn("short response", output)
                if 0x0A29 in failures:
                    self.assertIn("Initial timer-path inputs: unavailable", output)
                else:
                    self.assertIn("Controller-available predicate at CPU E255: unavailable", output)
                self.assertIn("no value inferred", output)

    def test_known_inhibit_is_false_even_when_other_status_reads_fail(self):
        device = InitializationDevice({0x0B62: b"\x01", 0xB432: b""}, {0xE765: 1})
        code, output = self.run_check(device)
        self.assertEqual(code, 1)
        self.assertIn("Controller-available predicate at CPU E255: FALSE (0B62 is nonzero).", output)
        self.assertNotIn("(B432 & 07) == 07:", output)
        self.assertNotIn("E765 bit 1 set:", output)
        self.assertEqual(self.commands(device).count(diagnostic.REQUEST_SENSE_CDB), 1)
        self.assertIn("command failed; no value inferred", output)

    def test_mode_conflicts_are_rejected_before_usb_imports(self):
        for option in ("--list", "--version-only", "--presence-only", "--probe-media"):
            with self.subTest(option=option), patch.dict(sys.modules, {"usb": None, "libusb_package": None}), \
                    redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as raised:
                diagnostic.main(["--initialization-only", option])
            self.assertEqual(raised.exception.code, 2)

    def test_print_python_still_exits_before_usb_imports(self):
        output = io.StringIO()
        with patch.dict(sys.modules, {"usb": None, "libusb_package": None}), redirect_stdout(output):
            code = diagnostic.main(["--initialization-only", "--print-python"])
        self.assertEqual(code, 0)
        self.assertEqual(output.getvalue().strip(), sys.executable)


if __name__ == "__main__":
    unittest.main()
