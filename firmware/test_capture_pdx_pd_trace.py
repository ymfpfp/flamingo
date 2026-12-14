"""Exercise the UART trace parser without serial devices or USB access."""

from contextlib import redirect_stderr, redirect_stdout
import io
import json
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import capture_pdx_pd_trace as trace


def frame(kind, payload):
    crc = trace.crc8(kind.encode() + payload)
    return b"\r\n@PD28" + kind.encode() + b":" + payload.hex().upper().encode() + f"*{crc:02X}\r\n".encode()


def identity_payload(*, length=22, vdm=0xFF00A841, header=0x508F):
    tx = header.to_bytes(2, "little") + vdm.to_bytes(4, "little")
    tx += bytes.fromhex("4C 17 40 54 00 00 00 00 00 00 62 24 0B 00 80 6D")
    return bytes((length, 0)) + bytes.fromhex("8F 10 01 A8 00 FF") + tx


def enter_payload(*, mode=0, response=3, tx_length=2):
    eudo = 0x0605E000 | mode << 28
    return bytes.fromhex("A8 10") + eudo.to_bytes(4, "little") + bytes((tx_length,)) + (0x0080 | response).to_bytes(2, "little") + bytes((0, mode))


class ParserTests(unittest.TestCase):
    def test_crc_reference(self):
        self.assertEqual(trace.crc8(b"123456789"), 0xF4)

    def test_every_single_split_and_one_byte_chunks(self):
        data = frame("I", identity_payload()) + frame("E", enter_payload())
        for split in range(len(data) + 1):
            parser = trace.TraceParser()
            parser.feed(data[:split])
            parser.feed(data[split:])
            parser.finish()
            self.assertEqual([r["kind"] for r in parser.records], ["I", "E"])
            self.assertEqual(parser.truncated_frames, 0)
        parser = trace.TraceParser()
        for byte in data:
            parser.feed(bytes((byte,)))
        self.assertEqual(len(parser.records), 2)

    def test_noise_crc_damage_and_truncation_recover(self):
        bad = bytearray(frame("I", identity_payload()))
        bad[12] = ord("1") if bad[12] != ord("1") else ord("2")
        parser = trace.TraceParser()
        parser.feed(b"garble\xff\x00" + bad + frame("E", enter_payload())[:19] + frame("E", enter_payload(mode=2)))
        parser.feed(frame("I", identity_payload())[:20])
        parser.finish()
        self.assertEqual(parser.checksum_errors, 1)
        self.assertEqual(parser.truncated_frames, 2)
        self.assertEqual(len(parser.records), 1)
        self.assertEqual(parser.records[0]["requested_mode"], "USB4")

    def test_unknown_kind_lowercase_wrong_length_and_shared_delimiter(self):
        parser = trace.TraceParser()
        parser.feed(frame("I", identity_payload()).replace(b"@PD28I", b"@PD28X"))
        parser.feed(frame("E", enter_payload()).lower())
        parser.feed(frame("E", enter_payload()[:-1]))
        good = frame("E", enter_payload())
        parser.feed(good + good[2:])
        parser.finish()
        self.assertEqual(len(parser.records), 2)
        self.assertGreater(parser.malformed_frames + parser.truncated_frames, 0)

    def test_bounded_noise_buffer(self):
        parser = trace.TraceParser()
        parser.feed(b"x" * 100000 + b"\r\n@PD")
        self.assertLessEqual(len(parser.buffer), len(trace.PREFIX))
        parser.feed(b"28E:" + frame("E", enter_payload())[9:])
        self.assertEqual(len(parser.records), 1)

    def test_identity_fields_and_svdm_minor_versions(self):
        for vdm, version in ((0xFF00A041, "2.0"), (0xFF00A841, "2.1")):
            record = trace.decode_record("I", identity_payload(vdm=vdm))
            fields = record["identity_ack"]
            self.assertEqual(fields["svdm_version"], version)
            self.assertTrue(fields["usb4_capability"])
            self.assertTrue(fields["id_header_modal_operation"])
            self.assertTrue(fields["ufp_tbt3_alternate_mode"])
            self.assertEqual(fields["ufp_highest_speed"], "USB4 Gen3")

    def test_invalid_identity_never_infers_capability(self):
        for payload in (identity_payload(length=18), identity_payload(header=0x408F),
                        identity_payload(vdm=0x1234A841), identity_payload(vdm=0xFF00A881),
                        identity_payload(vdm=0xFF00A842), identity_payload(vdm=0xFF00B041)):
            self.assertIsNone(trace.decode_record("I", payload)["identity_ack"])
        payload = bytearray(identity_payload())
        payload[14:18] = (0x6C40174C).to_bytes(4, "little")  # AMA, not a peripheral UFP VDO.
        self.assertIsNone(trace.decode_record("I", bytes(payload))["identity_ack"])

    def test_lowercase_hex_is_rejected_with_uppercase_prefix(self):
        data = frame("I", identity_payload())
        parser = trace.TraceParser()
        parser.feed(data[:9] + data[9:].lower())
        parser.finish()
        self.assertEqual(parser.records, [])
        self.assertEqual(parser.malformed_frames, 1)

    def test_unexpected_ufp_version_or_reserved_bit_keeps_raw_without_capability(self):
        original = 0x6D80000B
        malformed = [((original & 0x1FFFFFFF) | (version << 29))
                     for version in range(8) if version != 3]
        malformed.append(original | (1 << 28))
        for ufp in malformed:
            payload = bytearray(identity_payload())
            payload[26:30] = ufp.to_bytes(4, "little")
            parser = trace.TraceParser()
            parser.feed(frame("I", bytes(payload)))
            self.assertEqual(len(parser.records), 1)
            record = parser.records[0]
            self.assertEqual(record["payload_hex"], bytes(payload).hex().upper())
            self.assertIsNone(record["identity_ack"])
            self.assertIn("No capability is inferred", trace.describe(record))

    def test_enter_modes_and_response_names(self):
        for response, name in ((3, "Accept"), (4, "Reject"), (12, "Wait"), (16, "NotSupported")):
            record = trace.decode_record("E", enter_payload(response=response))
            self.assertEqual(record["requested_mode"], "USB2.0")
            self.assertEqual(record["control_response"], name)
            self.assertTrue(record["parsed_mode_matches_eudo"])
        self.assertEqual(trace.decode_record("E", enter_payload(mode=7))["requested_mode"], "reserved")

    def test_invalid_enter_layout_and_control_length(self):
        payload = bytearray(enter_payload(tx_length=6))
        payload[0] = 0xAF
        record = trace.decode_record("E", bytes(payload))
        self.assertFalse(record["enter_usb_layout_valid"])
        self.assertNotIn("requested_mode", record)
        self.assertFalse(record["tx_length_matches_header"])
        self.assertEqual(record["control_response"], "invalid control-response layout")

    def test_raw_bytes_saved_before_decode(self):
        chunks = [b"\xffnoisy", frame("E", enter_payload()), b"unfinished"]
        class Port:
            def read(self, length):
                return chunks.pop(0)
        ticks = iter((0, 0, 1, 2, 4))
        raw = io.BytesIO()
        parser = trace.TraceParser()
        output = []
        expected = b"".join(chunks)
        count = trace.capture_stream(Port(), raw, parser, 3, clock=lambda: next(ticks), emit=output.append)
        self.assertEqual(raw.getvalue(), expected)
        self.assertEqual(count, len(expected))
        self.assertEqual(len(output), 1)

    def test_cli_serial_configuration_and_outputs(self):
        settings = {}
        class Port:
            def __init__(self, **kwargs):
                settings.update(kwargs)
            def open(self):
                self.was_opened_with_dtr = self.dtr
            def close(self):
                self.closed = True
            def write(self, data):
                raise AssertionError("Capture must not write serial data")
        fake_port = Port()
        fake = SimpleNamespace(Serial=lambda **kwargs: (settings.update(kwargs) or fake_port), EIGHTBITS=8, PARITY_NONE="N", STOPBITS_ONE=1)
        def capture(port, raw, parser, seconds, **kwargs):
            data = b"garble" + frame("E", enter_payload())
            raw.write(data)
            parser.feed(data)
        with tempfile.TemporaryDirectory() as temp:
            out = Path(temp) / "capture"
            with patch.dict("sys.modules", {"serial": fake}), patch.object(trace, "capture_stream", capture), redirect_stdout(io.StringIO()):
                self.assertEqual(trace.main(["--port", "/dev/manual", "--out-dir", str(out)]), 0)
            summary = json.loads((out / "summary.json").read_text())
            self.assertEqual(summary["valid_record_count"], 1)
            self.assertTrue((out / "uart.raw").read_bytes().startswith(b"garble"))
            self.assertEqual(settings["baudrate"], 921600)
            self.assertTrue(settings["exclusive"])
            self.assertFalse(settings["xonxoff"] or settings["rtscts"] or settings["dsrdtr"])
            self.assertTrue(fake_port.was_opened_with_dtr)
            self.assertTrue(fake_port.closed)
            with patch.dict("sys.modules", {"serial": fake}), redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                trace.main(["--port", "/dev/manual", "--out-dir", str(out)])


if __name__ == "__main__":
    unittest.main()
