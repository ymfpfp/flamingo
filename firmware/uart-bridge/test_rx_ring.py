"""Build and run the ring's host-only C11 checks. No Pico SDK or hardware."""

from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


ROOT = Path(__file__).resolve().parent


class RingTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = shutil.which("clang") or shutil.which("gcc")
        if compiler is None:
            raise unittest.SkipTest("A host C11 compiler is required")
        cls.temp = tempfile.TemporaryDirectory(prefix="uart-rx-ring-")
        cls.addClassCleanup(cls.temp.cleanup)
        cls.binary = Path(cls.temp.name) / "test_rx_ring"
        subprocess.run([compiler, "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-pthread", str(ROOT / "test_rx_ring.c"), "-o", str(cls.binary)],
                       check=True, capture_output=True, text=True, timeout=10)

    def run_case(self, name):
        result = subprocess.run([str(self.binary), name], capture_output=True,
                                text=True, timeout=10)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        return result.stdout

    def test_empty_full_drop_wrap_and_partial_usb_acceptance(self):
        self.assertIn("rx_ring unit: passed", self.run_case("unit"))

    def test_two_threads_deliver_one_million_ordered_bytes_and_account_for_retries(self):
        self.assertIn("rx_ring stress: passed (1000000 bytes;", self.run_case("stress"))


if __name__ == "__main__":
    unittest.main()
