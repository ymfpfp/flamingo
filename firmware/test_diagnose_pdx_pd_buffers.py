"""Verify retained PD-buffer reads and conservative decoding without USB hardware."""

from collections import Counter
from contextlib import redirect_stderr, redirect_stdout
import io
import sys
import unittest
from unittest.mock import patch

import diagnose_pdx_usb as diagnostic
import test_diagnose_pdx_usb as fixtures


META = ((0xE400, 1), (0x0B01, 1), (0x0AED, 1))
SLOTS = tuple((0xE440 + 0x20 * index, 6) for index in range(16))
TX = (0xE420, 22)
VERSION = (0x07F0, 6)


def cdb(address, length):
    return bytes((0xE4, length, 0x50, address >> 8, address & 255, 0))


def enter_usb(mode=2, header=0x1088, *, eudo=None):
    value = (mode << 28) | 0x00123456 if eudo is None else eudo
    return header.to_bytes(2, "little") + value.to_bytes(4, "little")


def identity(ufp=0x28001234, header=0x508F):
    return (header.to_bytes(2, "little") + bytes.fromhex("41 A8 00 FF") +
            bytes.fromhex("10 32 54 76 98 BA DC FE 01 23 45 67") + ufp.to_bytes(4, "little"))


class PdDevice(fixtures.DiagnosticDevice):
    def __init__(self, *, before=(0, 1, 0), after=None, version=None,
                 rx=None, tx=None, overrides=None, statuses=None):
        super().__init__()
        self.before = before
        self.after = before if after is None else after
        self.version = bytes.fromhex("27 01 29 00 00 00") if version is None else version
        self.rx = {0: enter_usb()} if rx is None else rx
        self.tx = identity() if tx is None else tx
        self.overrides, self.statuses = overrides or {}, statuses or {}
        self.requests = Counter()

    def response(self, command, count):
        if command == diagnostic.REQUEST_SENSE_CDB:
            assert count == 18
            return bytes(18)
        allowed = (VERSION, *META, *SLOTS, TX)
        spec = next((spec for spec in allowed if command == cdb(*spec)), None)
        assert spec is not None, f"Unreviewed PD-buffer command: {command.hex()}"
        address, length = spec
        assert count == length
        key = (address, self.requests[address])
        if key in self.overrides:
            return self.overrides[key]
        if spec == VERSION:
            return self.version
        if spec in META:
            assert self.requests[address] in (1, 2)
            values = self.before if self.requests[address] == 1 else self.after
            return bytes([values[META.index(spec)]])
        if spec == TX:
            return self.tx
        return self.rx.get(SLOTS.index(spec), bytes(6))

    def write(self, endpoint, data, timeout):
        packet = bytes(data)
        command = packet[15:15 + packet[14]]
        self.status = 0
        if command[0] == 0xE4:
            address = int.from_bytes(command[3:5], "big")
            self.requests[address] += 1
            self.status = self.statuses.get((address, self.requests[address]), 0)
        return super().write(endpoint, data, timeout)


class PdBufferTests(unittest.TestCase):
    def commands(self, device):
        return [packet[15:15 + packet[14]] for _, packet, _ in device.writes]

    def sequence(self, count):
        return [cdb(*spec) for spec in (VERSION, *META, *SLOTS[:count], TX, *META)]

    def run_check(self, device, *, verbose=False):
        output = io.StringIO()
        with redirect_stdout(output):
            code = diagnostic.run_pd_buffer_check(diagnostic.BotTransport(device, 0x02, 0x81),
                                                   verbose=verbose)
        return code, output.getvalue()

    def test_enter_usb_decoder_checks_exact_shape_and_preserves_full_eudo(self):
        for mode in range(8):
            for ignored in (0, 0x0020, 0x0100, 0x0E00, 0x0F20):
                with self.subTest(mode=mode, ignored=ignored):
                    data = enter_usb(mode, 0x1088 | ignored)
                    self.assertEqual(diagnostic.decode_enter_usb_prefix(data),
                                     (mode, (mode << 28) | 0x00123456))
        for bit in range(16):
            if 0xF0DF & (1 << bit):
                self.assertIsNone(diagnostic.decode_enter_usb_prefix(enter_usb(header=0x1088 ^ (1 << bit))))
        self.assertIsNone(diagnostic.decode_enter_usb_prefix(enter_usb(eudo=0xA0123456)))
        for length in (0, 1, 5, 7):
            self.assertIsNone(diagnostic.decode_enter_usb_prefix((enter_usb() + b"\x00")[:length]))

    def test_identity_decoder_checks_header_vdm_prefix_length_and_ufp_position(self):
        for message_id in range(8):
            data = identity(0xFEDCBA98, 0x508F | (message_id << 9))
            self.assertEqual(diagnostic.decode_identity_buffer(data), 0xFEDCBA98)
        for bit in range(16):
            if 0xF1FF & (1 << bit):
                self.assertIsNone(diagnostic.decode_identity_buffer(identity(header=0x508F ^ (1 << bit))))
        for offset in range(2, 6):
            data = bytearray(identity())
            data[offset] ^= 1
            self.assertIsNone(diagnostic.decode_identity_buffer(data))
        for data in (b"", identity()[:-1], identity() + b"\x00"):
            self.assertIsNone(diagnostic.decode_identity_buffer(data))

    def test_exact_fixed_cli_sequence_for_one_and_sixteen_slots_and_known_versions(self):
        self.assertEqual(tuple((spec.address, spec.length) for spec in diagnostic.PD_BUFFER_META_SPECS), META)
        self.assertEqual(tuple((spec.address, spec.length) for spec in diagnostic.PD_RX_SLOT_SPECS), SLOTS)
        self.assertEqual((diagnostic.PD_TX_BUFFER_SPEC.address, diagnostic.PD_TX_BUFFER_SPEC.length), TX)
        for version, layout in (("24 01 29 00 00 00", (0, 1, 0)),
                                ("26 01 29 00 00 00", (0x40, 16, 15)),
                                ("27 01 29 00 00 00", (0, 1, 0))):
            with self.subTest(version=version, layout=layout):
                device = PdDevice(version=bytes.fromhex(version), before=layout)
                result = fixtures.CommandLineTests().run_main([device], ["--pd-buffers-only", "--verbose"])
                self.assertEqual(result.code, 0, result.err)
                self.assertEqual(self.commands(device), self.sequence(layout[1]))
                self.assertIn("candidate Enter_USB: requested USB mode USB4", result.out)
                self.assertIn("candidate Identity ACK", result.out)
                self.assertIn("USB4 capability bit is SET", result.out)
                self.assertIn("torn or stale", result.out)
                self.assertIn("not proof of transmission, acceptance, or link speed", result.out)
                result.utility.release_interface.assert_called_once_with(device, 0)
                result.utility.dispose_resources.assert_called_once_with(device)
                self.assertEqual(device.detached, [])
        for spec in (diagnostic.ReadSpec("extra", 0xE640, 6), diagnostic.ReadSpec("extra", 0xE440, 7)):
            with self.assertRaises(ValueError):
                diagnostic.build_e4_cdb(spec)

    def test_unknown_short_and_failed_versions_stop_before_metadata(self):
        for settings, sense in (({"version": bytes.fromhex("25 01 29 00 00 00")}, False),
                                ({"version": bytes.fromhex("27 01 29 00 00")}, False),
                                ({"statuses": {(0x07F0, 1): 1}}, True)):
            with self.subTest(settings=settings):
                device = PdDevice(**settings)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                expected = [cdb(*VERSION)] + ([diagnostic.REQUEST_SENSE_CDB] if sense else [])
                self.assertEqual(self.commands(device), expected)
                self.assertNotIn("candidate Enter_USB:", output)
                self.assertNotIn("candidate Identity ACK", output)

    def test_invalid_or_missing_before_metadata_prevents_all_buffer_reads(self):
        settings = [{"before": layout} for layout in ((0, 16, 0), (0x40, 1, 0),
                                                       (0, 0, 0), (0, 1, 1), (0x40, 16, 16))]
        settings.extend(({"overrides": {(0x0B01, 1): b""}}, {"statuses": {(0xE400, 1): 1}}))
        for values in settings:
            with self.subTest(values=values):
                device = PdDevice(**values)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                commands = [command for command in self.commands(device) if command != diagnostic.REQUEST_SENSE_CDB]
                self.assertEqual(commands, [cdb(*spec) for spec in (VERSION, *META)])
                self.assertNotIn("candidate Enter_USB:", output)
                self.assertNotIn("candidate Identity ACK", output)
                self.assertEqual(self.commands(device).count(diagnostic.REQUEST_SENSE_CDB),
                                 int("statuses" in values))

    def test_changed_invalid_or_unavailable_after_metadata_suppresses_every_decode(self):
        cases = ({"after": (0x41, 16, 0)}, {"after": (0x40, 16, 1)},
                 {"after": (0, 1, 0)}, {"after": (0x40, 1, 0)}, {"after": (0x40, 16, 16)},
                 {"overrides": {(0xE400, 2): b""}}, {"statuses": {(0x0AED, 2): 1}})
        for settings in cases:
            with self.subTest(settings=settings):
                device = PdDevice(before=(0x40, 16, 0), **settings)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                self.assertIn("no buffer decoding is reported", output)
                self.assertNotIn("candidate Enter_USB:", output)
                self.assertNotIn("candidate Identity ACK", output)
                self.assertEqual([command for command in self.commands(device)
                                  if command != diagnostic.REQUEST_SENSE_CDB], self.sequence(16))

    def test_individual_short_or_failed_buffers_do_not_erase_other_valid_findings(self):
        for target, failure in ((0xE440, "short"), (0xE440, "failed"),
                                (0xE420, "short"), (0xE420, "failed")):
            with self.subTest(target=hex(target), failure=failure):
                settings = ({"overrides": {(target, 1): enter_usb()[:5] if target == 0xE440 else identity()[:21]}}
                            if failure == "short" else {"statuses": {(target, 1): 1}})
                device = PdDevice(before=(0x40, 16, 0), rx={0: enter_usb(0), 1: enter_usb(2)}, **settings)
                code, output = self.run_check(device)
                self.assertEqual(code, 1)
                self.assertIn("no value inferred", output)
                self.assertIn("RX slot 1 candidate Enter_USB: requested USB mode USB4", output)
                if target == 0xE440:
                    self.assertNotIn("RX slot 0 candidate Enter_USB:", output)
                    self.assertIn("candidate Identity ACK", output)
                else:
                    self.assertIn("RX slot 0 candidate Enter_USB: requested USB mode USB2.0", output)
                    self.assertNotIn("candidate Identity ACK", output)
                self.assertEqual(self.commands(device).count(diagnostic.REQUEST_SENSE_CDB), int(failure == "failed"))

    def test_mode_labels_and_clear_capability_remain_candidate_findings(self):
        for mode, name in ((0, "USB2.0"), (1, "USB3.2"), (2, "USB4"), (7, "reserved")):
            with self.subTest(mode=mode):
                code, output = self.run_check(PdDevice(rx={0: enter_usb(mode)}, tx=identity(0x20001234)))
                self.assertEqual(code, 0)
                self.assertIn(f"candidate Enter_USB: requested USB mode {name}", output)
                self.assertIn("USB4 capability bit is CLEAR", output)
        code, output = self.run_check(PdDevice(rx={}, tx=bytes(22)))
        self.assertEqual(code, 0)
        self.assertIn("No matching Enter_USB candidate", output)
        self.assertNotIn("candidate Identity ACK", output)

    def test_cli_mode_conflicts_and_print_python_precede_usb_imports(self):
        for option in ("--list", "--version-only", "--presence-only", "--initialization-only",
                       "--usb4-entry-only", "--probe-media"):
            with self.subTest(option=option), patch.dict(sys.modules, {"usb": None, "libusb_package": None}), \
                    redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as raised:
                diagnostic.main(["--pd-buffers-only", option])
            self.assertEqual(raised.exception.code, 2)
        output = io.StringIO()
        with patch.dict(sys.modules, {"usb": None, "libusb_package": None}), redirect_stdout(output):
            code = diagnostic.main(["--pd-buffers-only", "--print-python"])
        self.assertEqual(code, 0)
        self.assertEqual(output.getvalue().strip(), sys.executable)


if __name__ == "__main__":
    unittest.main()
