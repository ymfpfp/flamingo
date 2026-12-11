"""Exercise JEDEC diagnostics with a fake adapter; no hardware is opened.

Run from the repository root:
    python3.13 -m unittest discover -s firmware -p 'test_read_jedec_id.py' -v
"""

from contextlib import redirect_stderr, redirect_stdout
import importlib.util
import io
from pathlib import Path
import sys
from types import ModuleType, SimpleNamespace
import unittest
from unittest.mock import Mock, call, patch


SPEC = importlib.util.spec_from_file_location(
    "read_jedec_id_under_test", Path(__file__).with_name("read_jedec_id.py")
)
reader = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(reader)


class JedecDiagnosticsTests(unittest.TestCase):
    def run_reader(self, responses=(), *, args=(), open_error=None):
        adapter = Mock(spec=["send"])
        adapter.send.side_effect = list(responses)
        constructor = Mock(return_value=adapter, side_effect=open_error)
        package = ModuleType("spi_adapter")
        package.SpiAdapter = constructor
        output, errors = io.StringIO(), io.StringIO()
        with (
            patch.dict(sys.modules, {"spi_adapter": package}),
            patch.object(reader, "version", return_value="0.0.6"),
            patch.object(reader.time, "sleep"),
            redirect_stdout(output),
            redirect_stderr(errors),
        ):
            code = reader.main(["--port", "FAKE_PORT", *args])
        return SimpleNamespace(
            code=code, out=output.getvalue(), err=errors.getvalue(),
            adapter=adapter, constructor=constructor,
        )

    def test_undefined_opcode_response_byte_does_not_change_the_id(self):
        result = self.run_reader(
            [bytes.fromhex(raw) for raw in ("00 EF 40 16", "FF EF 40 16", "9F EF 40 16")],
            args=["--diagnose"],
        )
        self.assertEqual(result.code, 0)
        self.assertIn("3/3 completed reads match EF 40 16; 1 distinct ID(s)", result.out)
        self.assertIn("RX returned:  FF EF 40 16", result.out)
        self.assertIn("RX byte 0 overlaps the opcode and is ignored", result.out)
        self.assertIn("PASS: All ID reads match", result.out)
        self.assertEqual(result.err, "")

    def test_all_zero_id_is_a_target_result_not_a_transport_error(self):
        result = self.run_reader([b"\x00" * 4] * 3, args=["--diagnose"])
        self.assertEqual(result.code, 1)
        self.assertIn("All received ID bits are LOW (00 00 00)", result.err)
        self.assertIn("does not prove a short or a failed flash", result.err)
        self.assertIn("00 00 00: 3 read(s)", result.out)
        self.assertNotIn("ERROR during", result.err)

    def test_all_one_id_does_not_claim_the_flash_is_absent(self):
        result = self.run_reader([b"\xff" * 4] * 3)
        self.assertEqual(result.code, 1)
        self.assertIn("All received ID bits are HIGH (FF FF FF)", result.err)
        self.assertIn("does not prove an absent or failed flash", result.err)
        self.assertNotIn("ERROR during", result.err)

    def test_stable_unexpected_id_is_not_reported_as_working_flash(self):
        result = self.run_reader([bytes.fromhex("00 EF 40 17")] * 3)
        self.assertEqual(result.code, 1)
        self.assertIn("Stable unexpected ID EF 40 17", result.err)
        self.assertIn("does not prove valid flash communication", result.err)
        self.assertIn("0/3 completed reads match EF 40 16; 1 distinct ID(s)", result.out)

    def test_differing_ids_are_classified_as_unreliable(self):
        result = self.run_reader([b"\x00" * 4, b"\xff" * 4, b"\x00" * 4])
        self.assertEqual(result.code, 1)
        self.assertIn("ID reads differ", result.err)
        self.assertIn("2 distinct ID(s)", result.out)
        self.assertIn("00 00 00: 2 read(s)", result.out)
        self.assertIn("FF FF FF: 1 read(s)", result.out)
        self.assertNotIn("All received ID bits are", result.err)

    def test_intermittent_correct_id_does_not_pass(self):
        result = self.run_reader([
            bytes.fromhex("00 EF 40 16"), b"\x00" * 4, bytes.fromhex("00 EF 40 16")
        ])
        self.assertEqual(result.code, 1)
        self.assertIn("2/3 completed reads match EF 40 16", result.out)
        self.assertIn("ID reads differ", result.err)
        self.assertNotIn("PASS: All ID reads", result.out)

    def test_no_adapter_response_is_not_an_all_zero_id(self):
        result = self.run_reader([None], args=["--diagnose"])
        self.assertEqual(result.code, 2)
        self.assertIn("RX returned:  (no response)", result.out)
        self.assertIn("ERROR during SPI read 1/3", result.err)
        self.assertIn("not an all-zero flash ID", result.err)
        self.assertNotIn("All received ID bits are LOW", result.err)
        self.assertNotIn("Summary:", result.out)
        self.assertEqual(result.adapter.send.call_count, 1)

    def test_wrong_response_lengths_are_adapter_errors(self):
        for raw in (b"", b"\x00\xef\x40", b"\x00\xef\x40\x16\x00"):
            with self.subTest(response=raw):
                result = self.run_reader([raw], args=["--diagnose"])
                self.assertEqual(result.code, 2)
                self.assertIn(f"Expected four SPI response bytes, got {len(raw)}", result.err)
                self.assertIn("No flash-ID conclusion is available", result.err)
                self.assertNotIn("PASS: All ID reads", result.out)
                self.assertEqual(result.adapter.send.call_count, 1)

    def test_later_transfer_error_retains_partial_results_without_passing(self):
        result = self.run_reader(
            [bytes.fromhex("00 EF 40 16"), OSError("serial read failed")],
            args=["--diagnose"],
        )
        self.assertEqual(result.code, 2)
        self.assertIn("Read 1/3: EF 40 16", result.out)
        self.assertIn("1/1 completed reads match EF 40 16", result.out)
        self.assertIn("ERROR during SPI read 2/3: OSError: serial read failed", result.err)
        self.assertIn("Stopped after 1/3 completed reads", result.err)
        self.assertNotIn("PASS: All ID reads", result.out)
        self.assertEqual(result.adapter.send.call_count, 2)

    def test_open_and_handshake_errors_are_identified_before_spi(self):
        for error in (OSError("port unavailable"), RuntimeError("bad adapter info"), AssertionError()):
            with self.subTest(error=type(error).__name__):
                result = self.run_reader(open_error=error, args=["--diagnose"])
                self.assertEqual(result.code, 2)
                self.assertIn("ERROR during opening adapter (serial connection, echo handshake, and adapter info)", result.err)
                self.assertNotIn("PASS: Host-to-adapter handshake", result.out)
                self.assertNotIn("Summary:", result.out)
                result.adapter.send.assert_not_called()

    def test_diagnostics_add_no_commands_and_preserve_transaction_settings(self):
        responses = [bytes.fromhex("00 EF 40 16")] * 2
        settings = ["--cs", "2", "--speed", "25000", "--reads", "2"]
        normal = self.run_reader(responses, args=settings)
        diagnostic = self.run_reader(responses, args=[*settings, "--diagnose"])
        expected_calls = [call(b"\x9f", extra_bytes=3, cs=2, mode=0, speed=25_000, read=True)] * 2
        self.assertEqual(normal.code, 0)
        self.assertEqual(diagnostic.code, 0)
        self.assertEqual(normal.adapter.send.call_args_list, expected_calls)
        self.assertEqual(diagnostic.adapter.send.call_args_list, expected_calls)
        diagnostic.constructor.assert_called_once_with(port="FAKE_PORT")
        self.assertIn("Expected mapping for the included UF2: CS2=GP12", diagnostic.out)
        self.assertIn("This mapping is not detected", diagnostic.out)
        self.assertIn("TX requested: 9F 00 00 00", diagnostic.out)
        self.assertIn("not measured SPI timing", diagnostic.out)
        self.assertNotIn("TX requested", normal.out)

    def test_exact_tx_echo_is_a_clue_without_a_definite_cause(self):
        result = self.run_reader([bytes.fromhex("9F 00 00 00")], args=["--reads", "1", "--diagnose"])
        self.assertEqual(result.code, 1)
        self.assertIn("RX equals TX", result.out)
        self.assertIn("pattern alone does not establish the cause", result.out)
        self.assertIn("All received ID bits are LOW", result.err)

    def test_adapter_only_loopback_still_uses_one_pattern_transaction(self):
        pattern = bytes.fromhex("9F A5 5A 00 FF")
        result = self.run_reader([pattern], args=["--loopback", "--diagnose"])
        self.assertEqual(result.code, 0)
        result.adapter.send.assert_called_once_with(pattern, cs=0, mode=0, speed=100_000, read=True)
        self.assertIn("disconnect all target-board wires", result.out)
        self.assertIn("PASS: Adapter SPI transmit/receive loopback", result.out)
        self.assertNotIn("Summary:", result.out)
        self.assertNotIn("PASS: All ID reads", result.out)

    def test_loopback_mismatch_is_not_a_flash_id_failure(self):
        result = self.run_reader([b"\x00" * 5], args=["--loopback"])
        self.assertEqual(result.code, 1)
        self.assertIn("Adapter loopback did not match", result.err)
        self.assertNotIn("Summary:", result.out)

    def test_incomplete_loopback_response_is_a_transport_error(self):
        for response in (None, b"\x9f\xa5"):
            with self.subTest(response=response):
                result = self.run_reader([response], args=["--loopback"])
                self.assertEqual(result.code, 2)
                self.assertIn("ERROR during adapter SPI loopback", result.err)


if __name__ == "__main__":
    unittest.main()
