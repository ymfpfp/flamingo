#!/usr/bin/env python3
# /// script
# requires-python = ">=3.12"
# dependencies = ["pyserial==3.5"]
# ///
"""Save and decode version-28 PDX UART observation records.

Importing this module opens no port. Only main opens the explicitly selected
921600-baud UART. No serial data is transmitted and no USB commands are sent.
"""

from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
import math
from pathlib import Path
import re
import sys
import time


BAUD = 921600
PREFIX = b"\r\n@PD28"
PAYLOAD_LENGTHS = {"I": 30, "E": 11}
HEX = re.compile(rb"[0-9A-F]+\Z")
LIMITS = [
    "UART records describe local firmware hooks, not a passive wire capture.",
    "Local TX completion does not prove GoodCRC, host receipt, or acceptance.",
    "Neither the requested mode nor an advertised capability proves active USB mode or link speed.",
    "The UART record checksum detects damaged records; it is not the USB PD wire CRC.",
]


def crc8(data: bytes) -> int:
    """CRC-8, polynomial 0x07, initial value zero, no reflection or XOR."""
    value = 0
    for byte in data:
        value ^= byte
        for _ in range(8):
            value = ((value << 1) ^ (0x07 if value & 0x80 else 0)) & 0xFF
    return value


def pd_header(data: bytes) -> dict:
    value = int.from_bytes(data, "little")
    count = (value >> 12) & 7
    return {
        "raw": f"0x{value:04X}", "type": value & 31,
        "revision_code": (value >> 6) & 3,
        "data_role": (value >> 5) & 1, "power_role": (value >> 8) & 1,
        "message_id": (value >> 9) & 7, "object_count": count,
        "extended": bool(value & 0x8000), "declared_bytes": 2 + 4 * count,
    }


def identity_ack(frame: bytes, tx_length: int) -> dict | None:
    """Decode capabilities only for a complete PD3 Identity ACK layout."""
    if len(frame) != 22 or tx_length != 22:
        return None
    header = pd_header(frame[:2])
    if (header["extended"] or header["object_count"] != 5
            or header["type"] != 15 or header["revision_code"] != 2
            or header["data_role"] != 0):
        return None
    vdm = int.from_bytes(frame[2:6], "little")
    major, minor = (vdm >> 13) & 3, (vdm >> 11) & 3
    if (vdm >> 16 != 0xFF00 or not vdm & 0x8000
            or vdm & 31 != 1 or (vdm >> 6) & 3 != 1
            or vdm & 0x0720 or major != 1 or minor not in (0, 1)):
        return None
    idh = int.from_bytes(frame[6:10], "little")
    product_type = (idh >> 27) & 7
    # PD3 hub/peripheral responses carry a UFP VDO in this fifth-object layout.
    if product_type not in (1, 2) or not idh & (1 << 30):
        return None
    ufp = int.from_bytes(frame[18:22], "little")
    # The pinned version-28 constructor uses UFP VDO1.3 and clears reserved bit28.
    if (ufp >> 29) & 7 != 3 or ufp & (1 << 28):
        return None
    speed = ufp & 7
    return {
        "vdm_header": f"0x{vdm:08X}", "svdm_version": f"2.{minor}",
        "id_header": f"0x{idh:08X}", "id_header_product_type": product_type,
        "id_header_modal_operation": bool(idh & (1 << 26)),
        "ufp_vdo": f"0x{ufp:08X}", "ufp_vdo_version": (ufp >> 29) & 7,
        "usb4_capability": bool(ufp & (1 << 27)),
        "ufp_tbt3_alternate_mode": bool(ufp & 8),
        "ufp_highest_speed_code": speed,
        "ufp_highest_speed": {0: "USB2 only", 1: "USB3.2 Gen1", 2: "USB3.2/USB4 Gen2",
                              3: "USB4 Gen3", 4: "USB4 Gen4"}.get(speed, "reserved"),
    }


def decode_record(kind: str, payload: bytes) -> dict:
    """Decode a payload only after the framing parser accepts its CRC."""
    if kind not in PAYLOAD_LENGTHS or len(payload) != PAYLOAD_LENGTHS[kind]:
        raise ValueError("Unknown record kind or incorrect payload length.")
    record = {"kind": kind, "payload_hex": payload.hex().upper()}
    if kind == "I":
        tx_length, tx_status = payload[:2]
        rx, tx = payload[2:8], payload[8:30]
        record.update(rx_prefix_hex=rx.hex().upper(), rx_header=pd_header(rx[:2]),
                      tx_prefix_hex=tx.hex().upper(), tx_header=pd_header(tx[:2]))
        record["identity_ack"] = identity_ack(tx, tx_length)
    else:
        rx, tx_length, tx, tx_status, parsed_mode = payload[:6], payload[6], payload[7:9], payload[9], payload[10]
        header = pd_header(rx[:2])
        eudo = int.from_bytes(rx[2:], "little")
        valid = (not header["extended"] and header["object_count"] == 1
                 and header["type"] == 8 and header["revision_code"] == 2
                 and not eudo & 0x80000000)
        mode = (eudo >> 28) & 7
        record.update(rx_prefix_hex=rx.hex().upper(), rx_header=header,
                      eudo=f"0x{eudo:08X}", enter_usb_layout_valid=valid,
                      parsed_mode_byte=parsed_mode, tx_header=pd_header(tx))
        if valid:
            record.update(requested_mode_code=mode,
                          requested_mode={0: "USB2.0", 1: "USB3.2", 2: "USB4"}.get(mode, "reserved"),
                          parsed_mode_matches_eudo=parsed_mode == mode)
        response = record["tx_header"]
        record["control_response"] = (
            {3: "Accept", 4: "Reject", 12: "Wait", 16: "NotSupported"}.get(response["type"], "other")
            if not response["extended"] and response["object_count"] == 0 and tx_length == 2
            else "invalid control-response layout"
        )
    record.update(tx_length=tx_length, tx_status=f"0x{tx_status:02X}",
                  tx_trigger_bit_clear=not bool(tx_status & 1),
                  tx_length_matches_header=tx_length == record["tx_header"]["declared_bytes"])
    return record


class TraceParser:
    """Incrementally accept fixed-length uppercase records amid arbitrary bytes."""

    def __init__(self):
        self.buffer = bytearray()
        self.records = []
        self.checksum_errors = 0
        self.malformed_frames = 0
        self.truncated_frames = 0

    def feed(self, data: bytes) -> list[dict]:
        self.buffer.extend(data)
        accepted = []
        while True:
            start = self.buffer.find(PREFIX)
            if start < 0:
                keep = 0
                for length in range(1, min(len(self.buffer), len(PREFIX) - 1) + 1):
                    if self.buffer[-length:] == PREFIX[:length]:
                        keep = length
                if len(self.buffer) > keep:
                    del self.buffer[:len(self.buffer) - keep]
                break
            if start:
                del self.buffer[:start]
            if len(self.buffer) < 9:
                break
            kind = chr(self.buffer[7])
            if kind not in PAYLOAD_LENGTHS or self.buffer[8] != ord(":"):
                self.malformed_frames += 1
                del self.buffer[0]
                continue
            digits = PAYLOAD_LENGTHS[kind] * 2
            size = 9 + digits + 5
            next_start = self.buffer.find(PREFIX, len(PREFIX))
            if 0 <= next_start < size - 2:
                self.truncated_frames += 1
                del self.buffer[:next_start]
                continue
            if len(self.buffer) < size:
                break
            frame = bytes(self.buffer[:size])
            if (not HEX.fullmatch(frame[9:9 + digits]) or frame[9 + digits:10 + digits] != b"*"
                    or not HEX.fullmatch(frame[10 + digits:12 + digits]) or frame[-2:] != b"\r\n"):
                self.malformed_frames += 1
                del self.buffer[0]
                continue
            payload = bytes.fromhex(frame[9:9 + digits].decode("ascii"))
            if crc8(kind.encode("ascii") + payload) != int(frame[10 + digits:12 + digits], 16):
                self.checksum_errors += 1
            else:
                record = decode_record(kind, payload)
                self.records.append(record)
                accepted.append(record)
            # Retain the delimiter so adjacent records can share one CRLF.
            del self.buffer[:size - 2]
        return accepted

    def finish(self) -> None:
        if self.buffer.startswith(PREFIX):
            self.truncated_frames += 1
        self.buffer.clear()


def describe(record: dict) -> str:
    if record["kind"] == "I":
        identity = record["identity_ack"]
        if identity is None:
            detail = "Identity layout or TX length did not pass. No capability is inferred."
        else:
            detail = (f"Identity ACK: UFP={identity['ufp_vdo']}, USB4 capability="
                      f"{'set' if identity['usb4_capability'] else 'clear'}, "
                      f"modal={identity['id_header_modal_operation']}, "
                      f"TBT3={identity['ufp_tbt3_alternate_mode']}, "
                      f"highest speed={identity['ufp_highest_speed']}.")
    elif record["enter_usb_layout_valid"]:
        detail = (f"Enter_USB requested {record['requested_mode']}, EUDO={record['eudo']}; "
                  f"local response={record['control_response']}.")
    else:
        detail = "Enter_USB layout did not pass. No requested mode is inferred."
    return (f"PD28 {record['kind']} CRC valid, payload={record['payload_hex']}: {detail} TX length={record['tx_length']}, "
            f"status={record['tx_status']}, header={record['tx_header']['raw']}.")


def capture_stream(port, raw_file, parser: TraceParser, seconds: float, *, clock=time.monotonic, emit=print) -> int:
    """Read an already-open port; preserve raw data before parser processing."""
    start = clock()
    count = 0
    while clock() - start < seconds:
        data = bytes(port.read(4096))
        if not data:
            continue
        raw_file.write(data)
        raw_file.flush()
        count += len(data)
        for record in parser.feed(data):
            emit(describe(record))
    return count


def duration(value: str) -> float:
    number = float(value)
    if not math.isfinite(number) or not 0 < number <= 120:
        raise argparse.ArgumentTypeError("Use a capture duration greater than zero and no more than 120 seconds.")
    return number


def main(argv=None) -> int:
    args_parser = argparse.ArgumentParser(description=__doc__)
    args_parser.add_argument("--port", required=True, help="Explicit UART port; no automatic selection")
    args_parser.add_argument("--out-dir", required=True, type=Path, help="New directory for uart.raw and summary.json")
    args_parser.add_argument("--seconds", type=duration, default=30.0, help="Capture duration, at most 120 seconds (default 30)")
    args = args_parser.parse_args(argv)
    try:
        args.out_dir.mkdir(parents=True, exist_ok=False)
    except OSError as error:
        args_parser.error(f"Use a fresh output directory: {error}")
    parser = TraceParser()
    status, error_text, result = "complete", None, 0
    started = datetime.now(timezone.utc).isoformat()
    port = None
    raw_path = args.out_dir / "uart.raw"
    print(f"Receiving {BAUD} baud, 8N1 on {args.port} for {args.seconds:g} seconds. DTR stays asserted while open.", flush=True)
    print("All bytes go to uart.raw. Only complete records with a valid CRC appear below.", flush=True)
    try:
        import serial

        with raw_path.open("xb") as raw_file:
            port = serial.Serial(port=None, baudrate=BAUD, bytesize=serial.EIGHTBITS,
                                 parity=serial.PARITY_NONE, stopbits=serial.STOPBITS_ONE,
                                 timeout=0.1, xonxoff=False, rtscts=False, dsrdtr=False,
                                 exclusive=True)
            port.dtr = True
            port.port = args.port
            port.open()
            print("UART open. Cold-boot Flamingo now.", flush=True)
            capture_stream(port, raw_file, parser, args.seconds,
                           emit=lambda text: print(text, flush=True))
    except KeyboardInterrupt:
        status, result = "interrupted", 130
    except Exception as error:
        status, error_text, result = "error", str(error), 1
        print(f"Capture stopped: {error}", file=sys.stderr, flush=True)
    finally:
        if port is not None:
            try:
                port.close()
            except Exception as error:
                status, error_text, result = "error", f"Port close failed: {error}", 1
        parser.finish()
        summary = {"protocol_version": 28, "port": args.port, "baud": BAUD,
                   "serial_format": "8N1", "flow_control": False, "exclusive": True,
                   "dtr_asserted_while_open": True,
                   "started_utc": started, "requested_seconds": args.seconds, "status": status,
                   "error": error_text, "raw_file": "uart.raw",
                   "raw_byte_count": raw_path.stat().st_size if raw_path.exists() else 0,
                   "valid_record_count": len(parser.records), "records": parser.records,
                   "checksum_errors": parser.checksum_errors, "malformed_frames": parser.malformed_frames,
                   "truncated_frames": parser.truncated_frames, "limits": LIMITS}
        (args.out_dir / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    print(f"Saved {summary['raw_byte_count']} bytes and {len(parser.records)} valid records in {args.out_dir}.", flush=True)
    if parser.checksum_errors or parser.malformed_frames or parser.truncated_frames:
        print(f"Discarded damaged records: CRC={parser.checksum_errors}, malformed={parser.malformed_frames}, truncated={parser.truncated_frames}.", flush=True)
    for limit in LIMITS:
        print(limit, flush=True)
    return result


if __name__ == "__main__":
    raise SystemExit(main())
