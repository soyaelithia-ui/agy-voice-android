#!/usr/bin/env python3
"""Exercise the real shim main functions against deterministic AAudio mocks."""
import os
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DISCONNECTED = "-899"
TIMEOUT = "-885"
ERROR = "-896"
PCM = b"\x01\x02\x03\x04"
RECORDED = b"\x5a" * 4


class RuntimeStatus(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cls.bin = Path(cls.temp.name)
        for name in ("arecord", "aplay"):
            subprocess.run(
                [os.environ.get("CC", "cc"), "-std=c11", "-D_POSIX_C_SOURCE=200809L",
                 "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "tests"),
                 str(ROOT / f"{name}.c"), str(ROOT / "tests/mock-aaudio.c"),
                 "-o", str(cls.bin / name)],
                check=True,
            )

    def run_shim(self, name, status=0, stdout=b"", diagnostic=None, **mock):
        env = {k: v for k, v in os.environ.items() if not k.startswith("MOCK_")}
        env.update({"MOCK_" + key: str(value) for key, value in mock.items()})
        args = [str(self.bin / name), "-q", "-t", "raw", "-f", "S16_LE", "-r",
                "24000" if name == "aplay" else "16000", "-c", "1", "-"]
        result = subprocess.run(args, input=PCM if name == "aplay" else b"",
                                capture_output=True, env=env, timeout=5)
        self.assertEqual(result.returncode, status, result.stderr.decode(errors="replace"))
        self.assertEqual(result.stdout, stdout)
        if diagnostic:
            self.assertIn(diagnostic.encode(), result.stderr)

    def test_playback_eof(self):
        self.run_shim("aplay", EXPECT_WRITTEN=2)

    def test_playback_requested_stop(self):
        self.run_shim("aplay", WRITE="stop", EXPECT_WRITTEN=0)

    def test_playback_stop_during_start(self):
        self.run_shim("aplay", START="stop", EXPECT_WRITTEN=0)

    def test_playback_timeout_then_success(self):
        self.run_shim("aplay", WRITE=TIMEOUT + ",0,2", EXPECT_WRITTEN=2)

    def test_playback_disconnected_then_success(self):
        self.run_shim("aplay", WRITE=DISCONNECTED + ",2", EXPECT_WRITTEN=2)

    def test_playback_start_disconnected_then_success(self):
        self.run_shim("aplay", START=DISCONNECTED + ",0", EXPECT_WRITTEN=2)

    def test_playback_write_fails(self):
        self.run_shim("aplay", status=1, WRITE=ERROR, diagnostic="write error")

    def test_playback_start_fails(self):
        self.run_shim("aplay", status=1, START=ERROR, diagnostic="failed to start")

    def test_playback_reopen_fails_during_start(self):
        self.run_shim("aplay", status=1, START=DISCONNECTED, OPEN="0," + ERROR,
                      diagnostic="failed to open")

    def test_playback_reopen_fails_during_write(self):
        self.run_shim("aplay", status=1, WRITE=DISCONNECTED, OPEN="0," + ERROR,
                      diagnostic="failed to open")

    def test_playback_restart_fails(self):
        self.run_shim("aplay", status=1, WRITE=DISCONNECTED, START="0," + ERROR,
                      diagnostic="failed to restart")

    def test_capture_requested_stop(self):
        self.run_shim("arecord", READ="2,stop", stdout=RECORDED)

    def test_capture_stop_during_start(self):
        self.run_shim("arecord", START="stop")

    def test_capture_closed_consumer(self):
        env = {k: v for k, v in os.environ.items() if not k.startswith("MOCK_")}
        env["MOCK_READ"] = "2"
        read_fd, write_fd = os.pipe()
        os.close(read_fd)
        try:
            result = subprocess.run([str(self.bin / "arecord")], stdout=write_fd,
                                    stderr=subprocess.PIPE, env=env, timeout=5)
            self.assertEqual(result.returncode, 0, result.stderr)
        finally:
            os.close(write_fd)

    def test_capture_timeout_then_success(self):
        self.run_shim("arecord", READ=TIMEOUT + ",0,2,stop", stdout=RECORDED)

    def test_capture_disconnected_then_success(self):
        self.run_shim("arecord", READ=DISCONNECTED + ",2,stop", stdout=RECORDED)

    def test_capture_read_fails(self):
        self.run_shim("arecord", status=1, READ=ERROR, diagnostic="read error")

    def test_capture_start_fails(self):
        self.run_shim("arecord", status=1, START=ERROR, diagnostic="failed to start")

    def test_capture_reopen_fails_after_permission_retry(self):
        self.run_shim("arecord", status=1, READ=DISCONNECTED, OPEN="0," + ERROR + "," + ERROR,
                      diagnostic="failed to open")

    def test_capture_restart_fails(self):
        self.run_shim("arecord", status=1, READ=DISCONNECTED, START="0," + ERROR,
                      diagnostic="failed to restart")


if __name__ == "__main__":
    unittest.main()
