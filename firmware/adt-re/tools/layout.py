#!/usr/bin/env python3
"""Identify the two code-bank views in the ADT ASM246x update bodies.

This is deliberately a narrow, evidence-driven loader, not a generic 8051
function finder. It accepts the layout observed in all 18 archived images and
refuses a body whose dispatcher or contiguous thunk table differs.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import struct
import zlib


BANK0_LENGTH = 0xFF6B
BANK1_BODY_OFFSET = BANK0_LENGTH
BANK1_CPU_BASE = 0x8000
BANK1_LENGTH = 0x7F6B
BODY_LENGTH = BANK0_LENGTH + BANK1_LENGTH
DISPATCHER_OFFSET = 0x0300
THUNK_TABLE_OFFSET = 0x0322
DISPATCHER = bytes.fromhex(
    "c0 08 74 03 c0 e0 c0 82 c0 83 75 08 0a 75 96 00 22 "
    "c0 08 74 03 c0 e0 c0 82 c0 83 75 08 1b 75 96 01 22"
)
SWITCH_HELPERS = (
    ("u8", 3, bytes.fromhex(
        "d0 83 d0 82 f8 e4 93 70 12 74 01 93 70 0d a3 a3 93 f8 "
        "74 01 93 f5 82 88 83 e4 73 74 02 93 68 60 ef a3 a3 a3 80 df"
    )),
    ("u32", 6, bytes.fromhex(
        "d0 83 d0 82 e4 93 70 12 74 01 93 70 0d a3 a3 93 f8 "
        "74 01 93 f5 82 88 83 e4 73 74 02 93 6c 70 12 74 03 93 "
        "6d 70 0c 74 04 93 6e 70 06 74 05 93 6f 60 dd "
        "a3 a3 a3 a3 a3 a3 80 ca"
    )),
)


def body_offset(bank: int, cpu_address: int) -> int:
    """Translate a CPU code address in the selected bank into a body offset."""
    if bank not in (0, 1):
        raise ValueError(f"unsupported bank: {bank}")
    if not 0 <= cpu_address < BANK0_LENGTH:
        raise ValueError(f"CPU address outside mapped body: {cpu_address:#x}")
    if bank == 0 or cpu_address < BANK1_CPU_BASE:
        return cpu_address
    if bank == 1:
        return BANK1_BODY_OFFSET + cpu_address - BANK1_CPU_BASE
    raise AssertionError("unreachable bank mapping")


def switch_candidates(body: bytes, helpers: list[dict]) -> tuple[list[dict], dict]:
    """Find well-formed inline tables; consumers must confirm the LCALL first.

    A byte search can also match data. These candidates are deliberately kept
    separate from the justified function seeds. Confirm that Ghidra decoded
    the candidate call as an instruction before applying its table or targets.
    """
    candidates = []
    block_seeds = {"bank0": set(), "bank1": set()}
    for bank in (0, 1):
        view = body[:BANK0_LENGTH] if bank == 0 else (
            body[:BANK1_CPU_BASE] + body[BANK1_BODY_OFFSET:]
        )
        for helper in helpers:
            needle = b"\x12" + helper["cpu_address"].to_bytes(2, "big")
            search_at = 0
            while True:
                call = view.find(needle, search_at)
                if call < 0:
                    break
                search_at = call + 1
                start = call + 3
                cursor = start
                entries = []
                default = None
                stride = helper["entry_stride"]
                for _ in range(257):
                    if cursor + 4 > len(view):
                        break
                    target = int.from_bytes(view[cursor:cursor + 2], "big")
                    if target == 0:
                        default = int.from_bytes(view[cursor + 2:cursor + 4], "big")
                        cursor += 4
                        break
                    if cursor + stride > len(view) or not 0 < target < BANK0_LENGTH:
                        break
                    entries.append({
                        "value": int.from_bytes(view[cursor + 2:cursor + stride], "big"),
                        "target_cpu_address": target,
                    })
                    cursor += stride
                if not entries or len(entries) > 256 or default is None:
                    continue
                if not 0 < default < BANK0_LENGTH:
                    continue
                targets = sorted({default} | {e["target_cpu_address"] for e in entries})
                # Case labels cannot address the bytes consumed as their own
                # table. Rejecting these improves raw-pattern discrimination.
                if any(start <= target < cursor for target in targets):
                    continue
                body_start = body_offset(bank, start)
                body_last = body_offset(bank, cursor - 1)
                if body_last - body_start != cursor - start - 1:
                    continue  # A table cannot cross the serialized bank gap.
                candidates.append({
                    "view": f"bank{bank}",
                    "call_cpu_address": call,
                    "call_body_offset": body_offset(bank, call),
                    "helper_cpu_address": helper["cpu_address"],
                    "kind": helper["kind"],
                    "table_cpu_start": start,
                    "table_cpu_end_exclusive": cursor,
                    "table_length": cursor - start,
                    "table_body_start": body_start,
                    "table_body_end_exclusive": body_last + 1,
                    "entries": entries,
                    "default_target_cpu_address": default,
                    "target_cpu_addresses": targets,
                    "targets": targets,
                    "validation": "well-formed candidate; confirm actual LCALL instruction before use",
                })
                block_seeds[f"bank{bank}"].update(targets)
    return candidates, {key: sorted(value) for key, value in block_seeds.items()}


def analyze_body(body: bytes) -> dict:
    """Return bank mapping, verified thunk targets, and justified entry seeds.

    A view contains shared code at 0000..7fff and the selected bank at
    8000..ff6a. Mapping is a static reconstruction supported by the explicit
    bank selector writes, return-stack dispatch, and high-address targets.
    It does not claim an independently measured boot-ROM mapping.
    """
    if len(body) != BODY_LENGTH:
        raise ValueError(f"expected {BODY_LENGTH} body bytes, got {len(body)}")
    actual_dispatcher = body[DISPATCHER_OFFSET:THUNK_TABLE_OFFSET]
    if actual_dispatcher != DISPATCHER:
        raise ValueError("bank dispatcher bytes do not match the observed ADT layout")

    seeds = {"bank0": set(), "bank1": set()}
    evidence = []

    def seed_common(address: int) -> None:
        seeds["bank0"].add(address)
        seeds["bank1"].add(address)

    def seed_target(bank: int, address: int) -> None:
        # Resolve through the same translation used to build the Ghidra views.
        body_offset(bank, address)
        if address < BANK1_CPU_BASE:
            seed_common(address)
        else:
            seeds[f"bank{bank}"].add(address)

    # The selectors start at 0300/0311. Their restore tails at 030a/031b
    # are not independent functions: the stack dispatcher returns into them.
    seed_common(0x0300)
    seed_common(0x0311)
    stubs = []
    cursor = THUNK_TABLE_OFFSET
    while cursor + 5 <= BANK1_CPU_BASE:
        chunk = body[cursor:cursor + 5]
        if chunk[0] != 0x90 or chunk[3] != 0x61 or chunk[4] not in (0x00, 0x11):
            break
        target = int.from_bytes(chunk[1:3], "big")
        bank = int(chunk[4] == 0x11)
        seed_common(cursor)
        seed_target(bank, target)
        stubs.append({
            "cpu_address": cursor,
            "body_offset": cursor,
            "target_bank": bank,
            "target_cpu_address": target,
            "target_body_offset": body_offset(bank, target),
            "bytes_hex": chunk.hex(" "),
        })
        cursor += 5
    if not stubs or not {0, 1}.issubset({s["target_bank"] for s in stubs}):
        raise ValueError("expected a contiguous thunk table targeting both banks")
    evidence.append({
        "kind": "bank_dispatcher",
        "body_offset": DISPATCHER_OFFSET,
        "bytes_hex": DISPATCHER.hex(" "),
        "interpretation": (
            "0300 and 0311 push the DPTR target as a return address, set "
            "direct byte 08 to 0a or 1b, write SFR 96 with 00 or 01, and RET "
            "into the selected target. The saved 03:08 return address restores "
            "the caller bank through 030a or 031b."
        ),
    })
    evidence.append({
        "kind": "contiguous_bank_thunks",
        "body_start": THUNK_TABLE_OFFSET,
        "body_end_exclusive": cursor,
        "count": len(stubs),
        "bank0_count": sum(s["target_bank"] == 0 for s in stubs),
        "bank1_count": sum(s["target_bank"] == 1 for s in stubs),
        "pattern": "90 target_hi target_lo 61 00|11 (MOV DPTR; AJMP 0300|0311)",
    })

    # Only seed a vector if it actually contains LJMP. Several unused vector
    # slots are occupied by ordinary function bodies, so blanket seeding every
    # standard vector would create false function starts.
    vectors = []
    for address in (0x0000, 0x0003, 0x000B, 0x0013, 0x001B, 0x0023, 0x002B):
        if body[address] == 0x02:
            target = int.from_bytes(body[address + 1:address + 3], "big")
            if target >= BANK0_LENGTH:
                raise ValueError(f"vector {address:#x} jumps outside mapped code")
            seed_common(address)
            seed_target(0, target)
            vectors.append({"cpu_address": address, "target_cpu_address": target})
    if not vectors or vectors[0]["cpu_address"] != 0:
        raise ValueError("missing reset LJMP")
    evidence.append({"kind": "explicit_ljmp_vectors", "vectors": vectors})

    # Keil switch helpers remove their LCALL return address and interpret the
    # following code bytes as a case table. Expose their exact entry points so
    # the disassembler can recover case blocks without treating table bytes
    # as executable fallthrough. Both signatures occur once in every image.
    switch_helpers = []
    common = body[:BANK1_CPU_BASE]
    for kind, stride, signature in SWITCH_HELPERS:
        helper = common.find(signature)
        if helper < 0 or common.find(signature, helper + 1) >= 0:
            raise ValueError(f"expected one exact Keil {kind} switch helper")
        seed_common(helper)
        switch_helpers.append({
            "kind": kind,
            "cpu_address": helper,
            "body_offset": helper,
            "entry_stride": stride,
            "bytes_hex": signature.hex(" "),
            "entry_encoding": "big-endian target16, then big-endian case value",
            "termination": "00 00 target_hi target_lo (default target)",
            "call_semantics": "no code fallthrough; table begins after LCALL operand",
        })
    evidence.append({"kind": "exact_keil_switch_helpers", "helpers": switch_helpers})
    tables, switch_seeds = switch_candidates(body, switch_helpers)

    # The second serialized bank starts with a routine at CPU 8000 in every
    # archived image. Preserve this as a layout entry, separate from vectors.
    seed_target(1, BANK1_CPU_BASE)
    evidence.append({
        "kind": "bank1_start",
        "body_offset": BANK1_BODY_OFFSET,
        "cpu_address": BANK1_CPU_BASE,
        "first_16_bytes_hex": body[BANK1_BODY_OFFSET:BANK1_BODY_OFFSET + 16].hex(" "),
        "basis": (
            "The FF6B split and CPU 8000 base are consistent across the 18 "
            "archived bodies, the bank thunks, and internal branch targets. "
            "This is static mapping evidence, not a boot-ROM capture."
        ),
    })
    return {
        "bank0_length": BANK0_LENGTH,
        "bank1_body_offset": BANK1_BODY_OFFSET,
        "bank1_cpu_base": BANK1_CPU_BASE,
        "bank1_length": BANK1_LENGTH,
        "shared_cpu_start": 0,
        "shared_length": BANK1_CPU_BASE,
        "seeds_by_view": {key: sorted(value) for key, value in seeds.items()},
        "stubs": stubs,
        "case_dispatch_helpers": switch_helpers,
        "switch_helpers": switch_helpers,
        "switch_tables": tables,
        "switch_seeds_by_view": switch_seeds,
        "evidence": evidence,
        "mapping_status": "statically corroborated; hardware boot mapping unmeasured",
    }


def unwrap_image(image: bytes) -> bytes:
    """Validate the complete vendor wrapper and return its code/data body."""
    if len(image) < 10:
        raise ValueError("truncated vendor image")
    length = struct.unpack_from("<I", image)[0]
    if len(image) != length + 10:
        raise ValueError("vendor length prefix does not match file length")
    body = image[4:4 + length]
    if image[-6] != 0xA5:
        raise ValueError("missing vendor A5 trailer marker")
    if image[-5] != sum(body) & 0xFF:
        raise ValueError("body additive checksum mismatch")
    if struct.unpack_from("<I", image, len(image) - 4)[0] != zlib.crc32(body):
        raise ValueError("body CRC32 mismatch")
    return body


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("images", type=Path, nargs="+")
    args = parser.parse_args()
    reports = []
    for path in args.images:
        image = path.read_bytes()
        reports.append({
            "image": str(path),
            "sha256": hashlib.sha256(image).hexdigest(),
            "layout": analyze_body(unwrap_image(image)),
        })
    print(json.dumps(reports, indent=2))


if __name__ == "__main__":
    main()
