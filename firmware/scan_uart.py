#!/usr/bin/env python3
# /// script
# requires-python = ">=3.12"
# dependencies = ["pyserial==3.5"]
# ///
"""Capture UART input at several requested baud rates without sending UART data."""

from __future__ import annotations

import argparse
import json
from pathlib import Path
import sys
import time


DEFAULT_BAUDS = (9600, 19200, 38400, 57600, 115200, 230400, 460800,
                 500000, 576000, 921600, 1000000, 1500000, 2000000, 3000000)
BANNERS = (b"FLAMINGO SDCC UART TEST v2\r\n", b"FLAMINGO SDCC UART TEST\r\n")


def baud_list(value: str) -> tuple[int, ...]:
    try:
        rates = tuple(dict.fromkeys(int(item) for item in value.split(",")))
    except ValueError as error:
        raise argparse.ArgumentTypeError("Use comma-separated integer baud rates.") from error
    if not rates or any(not 1 <= rate <= 4_000_000 for rate in rates):
        raise argparse.ArgumentTypeError("Use baud rates from 1 through 4000000.")
    return rates


def duration(value: str) -> float:
    seconds = float(value)
    if not 1 <= seconds <= 120:
        raise argparse.ArgumentTypeError("Use 1 through 120 seconds per rate.")
    return seconds


def save_summary(out_dir: Path, port: str, seconds: float, results: list[dict], state: str) -> None:
    summary = {"state": state, "port": port, "format": "8N1",
               "seconds_per_rate": seconds, "uart_data_transmitted": False,
               "baud_rates_are_requested_not_measured": True, "results": results}
    (out_dir / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")


def scan_bauds(connection, bauds: tuple[int, ...], seconds: float, out_dir: Path,
               *, clock=time.monotonic, sleep=time.sleep) -> list[dict]:
    results = []
    save_summary(out_dir, connection.port, seconds, results, "scanning")
    for baud in bauds:
        raw_path = out_dir / f"baud-{baud}.bin"
        data = bytearray()
        result = {"requested_baud": baud, "state": "captured", "raw_file": None}
        print(f"\n{baud:,} baud: listening for {seconds:g} seconds...", flush=True)
        try:
            connection.baudrate = baud
            sleep(0.2)
            connection.reset_input_buffer()
            deadline = clock() + seconds
            with raw_path.open("wb") as stream:
                result["raw_file"] = raw_path.name
                while clock() < deadline:
                    chunk = connection.read(4096)
                    if chunk:
                        data.extend(chunk)
                        stream.write(chunk)
        except KeyboardInterrupt:
            result["state"] = "interrupted"
            raise
        except (OSError, ValueError) as error:
            result["state"] = "error"
            result["error"] = str(error)
        finally:
            result["received_bytes"] = len(data)
            result["banners"] = [banner.decode("ascii").strip() for banner in BANNERS
                                  if banner in data]
            results.append(result)
            state = "interrupted" if result["state"] == "interrupted" else "scanning"
            save_summary(out_dir, connection.port, seconds, results, state)

        if result["state"] == "error":
            print(f"  ERROR: {result['error']}", flush=True)
        print(f"  Received: {len(data):,} bytes", flush=True)
        if data:
            print(f"  Hex:  {bytes(data[:64]).hex(' ')}", flush=True)
            print(f"  Text: {bytes(data[:160])!r}", flush=True)
        for banner in result["banners"]:
            print(f"  BANNER OBSERVED: {banner}", flush=True)

    errors = [result for result in results if result["state"] == "error"]
    save_summary(out_dir, connection.port, seconds, results,
                 "complete_with_errors" if errors else "complete")
    matched = [str(result["requested_baud"]) for result in results if result["banners"]]
    received = [str(result["requested_baud"]) for result in results if result["received_bytes"]]
    print("\nSummary", flush=True)
    if matched:
        print(f"  Complete banner observed at requested baud: {', '.join(matched)}.", flush=True)
        print("  Reopen the terminal at that rate to confirm repeated readable output.", flush=True)
    elif received:
        print(f"  Bytes received at requested baud: {', '.join(received)}.", flush=True)
        print("  No complete banner captured. A longer capture can collect a slow or partial banner.", flush=True)
    else:
        print("  No bytes received during the capture windows.", flush=True)
    if errors:
        print(f"  {len(errors)} rate(s) had errors; those are not successful silent captures.", flush=True)
    print(f"  Raw captures and summary: {out_dir.resolve()}", flush=True)
    return results


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True, help="UART Pico port used for the successful loopback")
    parser.add_argument("--out-dir", required=True, type=Path, help="New directory for raw captures and summary.json")
    parser.add_argument("--bauds", type=baud_list, default=DEFAULT_BAUDS, help="Comma-separated rates; default: 14 rates from 9600 through 3000000")
    parser.add_argument("--seconds", type=duration, default=5.0, help="Capture seconds at each rate (default: 5)")
    args = parser.parse_args(argv)
    connection = None
    try:
        args.out_dir.mkdir(parents=True, exist_ok=False)
        import serial

        # Keep the default asserted DTR: the Pico CDC bridge uses it to mark
        # the connection active. There are no UART write() calls in this tool.
        connection = serial.Serial(port=None, baudrate=args.bauds[0], timeout=0.1,
                                   bytesize=serial.EIGHTBITS, parity=serial.PARITY_NONE,
                                   stopbits=serial.STOPBITS_ONE, xonxoff=False,
                                   rtscts=False, dsrdtr=False, exclusive=True)
        connection.port = args.port
        connection.open()
        print(f"Port: {args.port} | 8N1 | receive only", flush=True)
        print("Requested rates are software settings, not measured wire timing.", flush=True)
        results = scan_bauds(connection, args.bauds, args.seconds, args.out_dir)
        return 2 if any(result["state"] == "error" for result in results) else 0
    except KeyboardInterrupt:
        print("\nCapture interrupted. Available bytes remain in the output directory.", file=sys.stderr)
        return 130
    except (ImportError, OSError, ValueError) as error:
        print(f"UART scan stopped: {error}", file=sys.stderr)
        return 2
    finally:
        if connection is not None:
            connection.close()


if __name__ == "__main__":
    raise SystemExit(main())
