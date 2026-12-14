"""Check the fixed USB4 identity-policy snapshot using fake USB BOT only."""

from contextlib import redirect_stderr, redirect_stdout
import io
import sys
import unittest
from unittest.mock import patch

import diagnose_pdx_usb as diagnostic
import test_diagnose_pdx_usb as fixtures


EXPECTED_READS = ((0x07F0, 6), (0x0A29, 2), (0x0AE8, 1), (0x0AF6, 1), (0x0AD6, 1))


def read_cdb(address, length):
    return bytes((0xE4, length, 0x50, address >> 8, address & 255, 0))


class EntryDevice(fixtures.DiagnosticDevice):
    def __init__(self, values=None, statuses=None):
        super().__init__()
        self.values = {0x07F0: bytes.fromhex("27 01 29 00 00 00"),
                       0x0A29: b"\x01\x04", 0x0AE8: b"\x00", 0x0AF6: b"\x02",
                       0x0AD6: b"\x02", **(values or {})}
        self.statuses = statuses or {}

    def response(self, cdb, count):
        if cdb == diagnostic.REQUEST_SENSE_CDB:
            assert count == 18
            return bytes(18)
        for address, length in EXPECTED_READS:
            if cdb == read_cdb(address, length):
                assert count == length
                return self.values[address]
        raise AssertionError(f"Unexpected command in USB4-entry-only mode: {cdb.hex()}")

    def write(self, endpoint, data, timeout):
        packet = bytes(data)
        cdb = packet[15:15 + packet[14]]
        self.status = self.statuses.get(int.from_bytes(cdb[3:5], "big"), 0) if cdb[0] == 0xE4 else 0
        return super().write(endpoint, data, timeout)


class Usb4EntryTests(unittest.TestCase):
    def commands(self, device):
        return [packet[15:15 + packet[14]] for _, packet, _ in device.writes]

    def run_check(self, device, *, verbose=False):
        output = io.StringIO()
        transport = diagnostic.BotTransport(device, 0x02, 0x81)
        with redirect_stdout(output):
            code = diagnostic.run_usb4_entry_check(transport, verbose=verbose)
        return code, output.getvalue()

    def test_exact_five_read_cli_sequence_for_all_three_known_versions(self):
        self.assertEqual(tuple((spec.address, spec.length) for spec in diagnostic.USB4_ENTRY_READ_SPECS),
                         EXPECTED_READS)
        self.assertEqual(diagnostic.USB4_ENTRY_READ_SPECS[-1].name, "pd_parser_scratch")
        for version in ("24 01 29 00 00 00", "26 01 29 00 00 00", "27 01 29 00 00 00"):
            with self.subTest(version=version):
                device = EntryDevice({0x07F0: bytes.fromhex(version)})
                result = fixtures.CommandLineTests().run_main([device], ["--usb4-entry-only", "--verbose"])
                self.assertEqual(result.code, 0, result.err)
                self.assertEqual(self.commands(device), [read_cdb(*spec) for spec in EXPECTED_READS])
                self.assertEqual(device.control_reads, [(0x81, 0x0A, 0, 0, 1, 2000)])
                self.assertEqual(device.detached, [])
                result.utility.release_interface.assert_called_once_with(device, 0)
                result.utility.dispose_resources.assert_called_once_with(device)
                self.assertIn("sequential reads, not an atomic snapshot", result.out)
                self.assertIn("E4 handling clears bit 1 of CC38 and CC3A", result.out)

    def test_unknown_short_or_failed_version_stops_before_all_policy_reads(self):
        version_cdb = read_cdb(0x07F0, 6)
        cases = (({0x07F0: bytes.fromhex("25 01 29 00 00 00")}, {}, [version_cdb]),
                 ({0x07F0: bytes.fromhex("27 01 29 00 00 01")}, {}, [version_cdb]),
                 ({0x07F0: bytes.fromhex("27 01 29 00 00")}, {}, [version_cdb]),
                 ({}, {0x07F0: 1}, [version_cdb, diagnostic.REQUEST_SENSE_CDB]))
        for values, statuses, commands in cases:
            with self.subTest(values=values, statuses=statuses):
                device = EntryDevice(values, statuses)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                self.assertEqual(self.commands(device), commands)
                self.assertNotIn("USB4-entry inputs", output)
                self.assertNotIn("would advertise", output)
                self.assertNotIn("would omit", output)

    def test_capability_prediction_uses_only_a29_low_two_bits_in_the_reviewed_branch(self):
        for flags in (0x00, 0xFC, 0xFD, 0xFE, 0xFF):
            with self.subTest(flags=flags):
                code, output = self.run_check(EntryDevice({0x0A29: bytes([flags, 0x85])}))
                self.assertEqual(code, 0)
                expected = "would advertise USB4 capability" if flags & 3 else "would omit USB4 capability"
                other = "would omit USB4 capability" if flags & 3 else "would advertise USB4 capability"
                self.assertIn(expected, output)
                self.assertNotIn(other, output)
                self.assertIn("not what the Mac received or accepted", output)

    def test_special_policy_diverts_normal_identity_without_predicting_a_reply(self):
        for policy in (1, 0x80):
            with self.subTest(policy=policy):
                code, output = self.run_check(EntryDevice({0x0AE8: bytes([policy])}))
                self.assertEqual(code, 0)
                self.assertIn("Special PD policy is active: the reviewed normal Discover Identity path is diverted", output)
                self.assertIn("No normal Identity response or USB4 capability is inferred", output)
                self.assertNotIn("would advertise", output)
                self.assertNotIn("would omit", output)

    def test_other_revision_does_not_become_an_unsupported_hardware_conclusion(self):
        for revision in (0, 1, 3, 0xFF):
            with self.subTest(revision=revision):
                code, output = self.run_check(EntryDevice({0x0AF6: bytes([revision])}))
                self.assertEqual(code, 0)
                self.assertIn("does not select the reviewed UFP-VDO branch (requires PD header revision code 2)", output)
                self.assertIn("No USB4 capability conclusion", output)
                self.assertNotIn("unsupported", output.lower())
                self.assertNotIn("would advertise", output)
                self.assertNotIn("would omit", output)

    def test_missing_required_policy_inputs_do_not_fabricate_a_capability(self):
        cases = (({0x0A29: b"\x01"}, {}), ({0x0AE8: b""}, {}),
                 ({0x0AF6: b""}, {}), ({}, {0x0AE8: 1}))
        for values, statuses in cases:
            with self.subTest(values=values, statuses=statuses):
                device = EntryDevice(values, statuses)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                self.assertIn("Capability prediction unavailable", output)
                self.assertIn("no value inferred", output)
                self.assertNotIn("would advertise", output)
                self.assertNotIn("would omit", output)
                self.assertEqual(self.commands(device).count(diagnostic.REQUEST_SENSE_CDB), bool(statuses))

    def test_ad6_is_shared_scratch_and_its_failure_does_not_erase_independent_inputs(self):
        for scratch in (0, 1, 2):
            with self.subTest(scratch=scratch):
                code, output = self.run_check(EntryDevice({0x0AD6: bytes([scratch])}))
                self.assertEqual(code, 0)
                self.assertIn(f"Shared PD parser byte [0x0AD6]: {scratch:02X}", output)
                self.assertIn("AD6 is reused by other PD handlers; its current parser context is unverified", output)
                self.assertIn("do not establish negotiated USB mode or link speed", output)
                self.assertNotIn("last decoded", output.lower())
                self.assertNotIn("last_enter_usb_mode", output)
        device = EntryDevice(statuses={0x0AD6: 1})
        code, output = self.run_check(device)
        self.assertEqual(code, 1)
        self.assertIn("would advertise USB4 capability", output)
        self.assertEqual(self.commands(device).count(diagnostic.REQUEST_SENSE_CDB), 1)

    def test_mode_conflicts_and_print_python_are_handled_before_usb_imports(self):
        for option in ("--list", "--version-only", "--presence-only", "--initialization-only", "--probe-media"):
            with self.subTest(option=option), patch.dict(sys.modules, {"usb": None, "libusb_package": None}), \
                    redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as raised:
                diagnostic.main(["--usb4-entry-only", option])
            self.assertEqual(raised.exception.code, 2)
        output = io.StringIO()
        with patch.dict(sys.modules, {"usb": None, "libusb_package": None}), redirect_stdout(output):
            code = diagnostic.main(["--usb4-entry-only", "--print-python"])
        self.assertEqual(code, 0)
        self.assertEqual(output.getvalue().strip(), sys.executable)


if __name__ == "__main__":
    unittest.main()
