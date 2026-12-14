"""Exercise UART capture with a strict receiver and deterministic time. No ports open."""

import argparse
from contextlib import redirect_stderr, redirect_stdout
import io
import json
from pathlib import Path
import sys
import tempfile
from types import ModuleType
import unittest
from unittest.mock import patch

import scan_uart as scanner


EXPECTED_BAUDS = (9600, 19200, 38400, 57600, 115200, 230400, 460800,
                  500000, 576000, 921600, 1000000, 1500000, 2000000, 3000000)
V1 = b"FLAMINGO SDCC UART TEST\r\n"
V2 = b"FLAMINGO SDCC UART TEST v2\r\n"


class Clock:
    def __init__(self):
        self.now = 0.0
        self.sleeps = []

    def monotonic(self):
        return self.now

    def sleep(self, seconds):
        self.sleeps.append(seconds)
        self.now += seconds


class Receiver:
    """Only the scanner's receive-side serial API is available."""

    def __init__(self, clock, chunks=None):
        self.clock = clock
        self.chunks = {baud: list(items) for baud, items in (chunks or {}).items()}
        self.port = "/dev/fake-uart"
        self.baud_changes = []
        self.reads = []
        self.resets = []
        self.open_calls = self.close_calls = 0
        self.open_error = None
        self.baud_errors = {}
        self.reset_errors = {}
        self._baudrate = None

    def __setattr__(self, name, value):
        if name in {"dtr", "rts", "break_condition"}:
            raise AssertionError(f"Unexpected control-line change: {name}")
        super().__setattr__(name, value)

    @property
    def baudrate(self):
        return self._baudrate

    @baudrate.setter
    def baudrate(self, baud):
        self.baud_changes.append(baud)
        if baud in self.baud_errors:
            raise self.baud_errors[baud]
        self._baudrate = baud

    def open(self):
        self.open_calls += 1
        if self.open_error:
            raise self.open_error

    def close(self):
        self.close_calls += 1

    def reset_input_buffer(self):
        self.resets.append(self.baudrate)
        if self.baudrate in self.reset_errors:
            raise self.reset_errors[self.baudrate]

    def read(self, count):
        assert count == 4096
        self.reads.append((self.baudrate, count))
        self.clock.now += 0.25
        queue = self.chunks.setdefault(self.baudrate, [])
        value = queue.pop(0) if queue else b""
        if isinstance(value, BaseException):
            raise value
        return value

    def write(self, *args, **kwargs):
        raise AssertionError("A baud scan must never transmit UART data")

    def reset_output_buffer(self):
        raise AssertionError("A baud scan must not touch the transmit buffer")

    def flush(self):
        raise AssertionError("A baud scan must not flush UART output")


class ScanTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="uart-scan-test-")
        self.addCleanup(self.temp.cleanup)
        self.directory = Path(self.temp.name)
        self.clock = Clock()

    def scan(self, receiver, bauds, seconds=1):
        output = io.StringIO()
        with redirect_stdout(output):
            result = scanner.scan_bauds(receiver, bauds, seconds, self.directory,
                                        clock=self.clock.monotonic, sleep=self.clock.sleep)
        return result, output.getvalue()

    def summary(self, directory=None):
        return json.loads(((directory or self.directory) / "summary.json").read_text())

    def run_main(self, receiver, arguments=()):
        module = ModuleType("serial")
        module.EIGHTBITS, module.PARITY_NONE, module.STOPBITS_ONE = 8, "N", 1
        settings = []

        def create(**kwargs):
            settings.append(kwargs)
            return receiver

        module.Serial = create
        actual_scan = scanner.scan_bauds

        def timed_scan(connection, bauds, seconds, out_dir):
            return actual_scan(connection, bauds, seconds, out_dir,
                               clock=self.clock.monotonic, sleep=self.clock.sleep)

        output, errors = io.StringIO(), io.StringIO()
        session = self.directory / "session"
        with patch.dict(sys.modules, {"serial": module}), \
                patch.object(scanner, "scan_bauds", side_effect=timed_scan), \
                redirect_stdout(output), redirect_stderr(errors):
            code = scanner.main(["--port", receiver.port, "--out-dir", str(session),
                                 "--seconds", "1", *arguments])
        return code, output.getvalue(), errors.getvalue(), settings, session

    def test_defaults_and_argument_bounds(self):
        self.assertEqual(scanner.DEFAULT_BAUDS, EXPECTED_BAUDS)
        self.assertEqual(scanner.baud_list("921600,9600,921600"), (921600, 9600))
        for text in ("", "0", "4000001", "9600,garbage", "9600,"):
            with self.subTest(text=text), self.assertRaises(argparse.ArgumentTypeError):
                scanner.baud_list(text)
        for text in ("0", "0.99", "121", "nan", "inf"):
            with self.subTest(text=text), self.assertRaises(argparse.ArgumentTypeError):
                scanner.duration(text)
        self.assertEqual(scanner.duration("1"), 1)
        self.assertEqual(scanner.duration("120"), 120)

    def test_silent_capture_is_bounded_and_retains_every_raw_file(self):
        receiver = Receiver(self.clock)
        results, output = self.scan(receiver, EXPECTED_BAUDS)
        self.assertEqual(len(receiver.reads), 4 * len(EXPECTED_BAUDS))
        self.assertEqual(receiver.baud_changes, list(EXPECTED_BAUDS))
        self.assertEqual(receiver.resets, list(EXPECTED_BAUDS))
        self.assertTrue(all(row["state"] == "captured" and row["received_bytes"] == 0 for row in results))
        for row in results:
            self.assertEqual((self.directory / row["raw_file"]).read_bytes(), b"")
        summary = self.summary()
        self.assertEqual(summary["state"], "complete")
        self.assertEqual(summary["results"], results)
        self.assertFalse(summary["uart_data_transmitted"])
        self.assertTrue(summary["baud_rates_are_requested_not_measured"])
        self.assertIn("No bytes received during the capture windows", output)

    def test_complete_v1_and_v2_banners_survive_chunk_boundaries(self):
        receiver = Receiver(self.clock, {
            9600: [b"\xff\x00" + V1[:5], V1[5:18], V1[18:] + b"\x80"],
            921600: [V2[:1], V2[1:23], V2[23:]],
        })
        results, output = self.scan(receiver, (9600, 921600))
        self.assertEqual(results[0]["banners"], [V1.decode().strip()])
        self.assertEqual(results[1]["banners"], [V2.decode().strip()])
        self.assertEqual((self.directory / "baud-9600.bin").read_bytes(), b"\xff\x00" + V1 + b"\x80")
        self.assertEqual((self.directory / "baud-921600.bin").read_bytes(), V2)
        self.assertIn("BANNER OBSERVED", output)
        self.assertIn("ff 00", output)
        self.assertIn("\\xff\\x00", output)

    def test_partial_and_binary_data_do_not_claim_a_banner(self):
        data = b"U\r\nFLAMINGO SDCC UART TEST v2\r\xff\x00"
        result, output = self.scan(Receiver(self.clock, {115200: [data]}), (115200,))
        self.assertEqual(result[0]["banners"], [])
        self.assertEqual(result[0]["received_bytes"], len(data))
        self.assertEqual((self.directory / "baud-115200.bin").read_bytes(), data)
        self.assertNotIn("BANNER OBSERVED", output)
        self.assertIn("No complete banner captured", output)

    def test_marker_parts_from_different_rates_are_not_combined(self):
        result, _ = self.scan(Receiver(self.clock, {9600: [V2[:17]], 19200: [V2[17:]]}), (9600, 19200))
        self.assertEqual([row["banners"] for row in result], [[], []])
        self.assertEqual([row["received_bytes"] for row in result], [17, len(V2) - 17])

    def test_read_failure_keeps_partial_data_and_does_not_become_silence(self):
        receiver = Receiver(self.clock, {9600: [b"\x00partial", OSError("receiver disconnected")]})
        results, output = self.scan(receiver, (9600, 19200))
        self.assertEqual(results[0]["state"], "error")
        self.assertEqual(results[0]["received_bytes"], 8)
        self.assertIn("disconnected", results[0]["error"])
        self.assertEqual((self.directory / "baud-9600.bin").read_bytes(), b"\x00partial")
        self.assertEqual(results[1]["state"], "captured")
        self.assertEqual(self.summary()["state"], "complete_with_errors")
        self.assertIn("not successful silent captures", output)

    def test_unsupported_rate_and_input_reset_failure_are_errors(self):
        receiver = Receiver(self.clock)
        receiver.baud_errors[9600] = ValueError("unsupported baud")
        receiver.reset_errors[19200] = OSError("input unavailable")
        results, _ = self.scan(receiver, (9600, 19200, 38400))
        self.assertEqual([row["state"] for row in results], ["error", "error", "captured"])
        self.assertEqual([row["raw_file"] for row in results[:2]], [None, None])
        self.assertTrue(all(baud == 38400 for baud, _ in receiver.reads))
        self.assertEqual(self.summary()["state"], "complete_with_errors")

    def test_interrupt_saves_partial_raw_bytes_and_summary(self):
        receiver = Receiver(self.clock, {9600: [b"before-interrupt", KeyboardInterrupt()]})
        with redirect_stdout(io.StringIO()), self.assertRaises(KeyboardInterrupt):
            scanner.scan_bauds(receiver, (9600, 19200), 1, self.directory,
                               clock=self.clock.monotonic, sleep=self.clock.sleep)
        summary = self.summary()
        self.assertEqual(summary["state"], "interrupted")
        self.assertEqual(len(summary["results"]), 1)
        self.assertEqual(summary["results"][0]["state"], "interrupted")
        self.assertEqual(summary["results"][0]["received_bytes"], 16)
        self.assertEqual((self.directory / "baud-9600.bin").read_bytes(), b"before-interrupt")

    def test_main_opens_once_with_receive_settings_and_always_closes(self):
        receiver = Receiver(self.clock)
        code, _, errors, settings, session = self.run_main(receiver)
        self.assertEqual(code, 0, errors)
        self.assertEqual((receiver.open_calls, receiver.close_calls), (1, 1))
        self.assertEqual(receiver.baud_changes, list(EXPECTED_BAUDS))
        self.assertEqual(settings, [{"port": None, "baudrate": 9600, "timeout": 0.1,
                                     "bytesize": 8, "parity": "N", "stopbits": 1,
                                     "xonxoff": False, "rtscts": False, "dsrdtr": False,
                                     "exclusive": True}])
        self.assertEqual(self.summary(session)["format"], "8N1")

    def test_main_refuses_existing_session_before_constructing_serial(self):
        session = self.directory / "session"
        session.mkdir()
        (session / "canary").write_bytes(b"keep")
        receiver = Receiver(self.clock)
        code, _, _, settings, _ = self.run_main(receiver)
        self.assertEqual(code, 2)
        self.assertEqual(settings, [])
        self.assertEqual(receiver.open_calls, 0)
        self.assertEqual((session / "canary").read_bytes(), b"keep")

    def test_main_returns_error_and_closes_after_capture_failure(self):
        receiver = Receiver(self.clock, {9600: [OSError("read failed")]})
        code, _, _, _, session = self.run_main(receiver, ["--bauds", "9600"])
        self.assertEqual(code, 2)
        self.assertEqual(receiver.close_calls, 1)
        self.assertEqual(self.summary(session)["results"][0]["state"], "error")

    def test_main_closes_on_open_failure(self):
        receiver = Receiver(self.clock)
        receiver.open_error = OSError("busy port")
        code, _, errors, _, _ = self.run_main(receiver, ["--bauds", "9600"])
        self.assertEqual(code, 2)
        self.assertIn("busy port", errors)
        self.assertEqual((receiver.open_calls, receiver.close_calls), (1, 1))

    def test_main_interruption_closes_and_preserves_capture(self):
        receiver = Receiver(self.clock, {9600: [b"saved", KeyboardInterrupt()]})
        code, _, errors, _, session = self.run_main(receiver, ["--bauds", "9600"])
        self.assertEqual(code, 130)
        self.assertEqual(receiver.close_calls, 1)
        self.assertIn("interrupted", errors)
        self.assertEqual(self.summary(session)["state"], "interrupted")
        self.assertEqual((session / "baud-9600.bin").read_bytes(), b"saved")


if __name__ == "__main__":
    unittest.main()
