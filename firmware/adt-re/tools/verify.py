#!/usr/bin/env python3
"""Audit ADT reconstruction provenance and its machine-readable exports.

Raw Ghidra output is analysis C, so only the annotated C receives a compiler
syntax check. This tool never opens a serial port or executes vendor code.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import zlib


REPO = Path(__file__).resolve().parents[3]
DEFAULT_ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCES = REPO / "outputs/pdx-firmware-research-2026-12-08/firmware"
BANK1_BODY_OFFSET = 0xFF6B
BANK1_CPU_BASE = 0x8000
EXPLICIT_PDX_IMAGE = "AS_USB4_240129_00_00_00  PDX.bin"


class Audit:
    def __init__(self) -> None:
        self.errors: list[str] = []
        self.checks = 0

    def require(self, condition: bool, message: str) -> bool:
        self.checks += 1
        if not condition:
            self.errors.append(message)
        return bool(condition)


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def number(value: int | str) -> int:
    return int(value, 0) if isinstance(value, str) else int(value)


def source_bodies(audit: Audit, source_dir: Path, provenance: Path) -> dict[str, dict]:
    """Read every recorded image and independently check its wrapper."""
    expected = json.loads(provenance.read_text())
    bodies = {}
    audit.require(len(expected["images"]) == 18, "provenance must contain 18 images")
    for record in expected["images"]:
        name = Path(record["archive_path"]).name
        path = source_dir / name
        if not audit.require(path.is_file(), f"missing source image: {path}"):
            continue
        raw = path.read_bytes()
        if not audit.require(len(raw) >= 10, f"truncated source image: {name}"):
            continue
        length = struct.unpack_from("<I", raw)[0]
        if not audit.require(len(raw) == length + 10, f"invalid wrapper length: {name}"):
            continue
        body = raw[4 : 4 + length]
        audit.require(sha256(raw) == record["sha256"], f"source SHA256 mismatch: {name}")
        audit.require(len(raw) == record["size_bytes"], f"source size mismatch: {name}")
        audit.require(length == 98006, f"unexpected body size: {name}")
        audit.require(raw[4 + length] == 0xA5, f"invalid trailer marker: {name}")
        audit.require(raw[5 + length] == sum(body) & 0xFF, f"invalid additive checksum: {name}")
        crc32 = struct.unpack_from("<I", raw, 6 + length)[0]
        audit.require(crc32 == zlib.crc32(body), f"invalid CRC32: {name}")
        bodies[name] = {"raw": raw, "body": body, "record": record, "path": path}
    return bodies


def check_annotated_c(audit: Audit, root: Path) -> dict:
    files = sorted((root / "annotated").glob("*.c"))
    audit.require(bool(files), "annotated C files are missing")
    compiler = shutil.which("clang") or shutil.which("cc")
    if not audit.require(compiler is not None, "no C compiler available for annotated syntax check"):
        return {"compiler": None, "files": [], "passed": False}
    results = []
    for path in files:
        result = subprocess.run(
            [compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", str(path)],
            capture_output=True,
            text=True,
            check=False,
        )
        passed = result.returncode == 0
        audit.require(passed, f"annotated C syntax failed: {path.name}\n{result.stderr}")
        results.append({"file": path.name, "passed": passed})
    return {"compiler": compiler, "files": results, "passed": all(x["passed"] for x in results)}


def check_annotated_evidence(audit: Audit, root: Path, bodies: dict[str, dict], filename: str = "evidence.json") -> dict:
    evidence = json.loads((root / "annotated" / filename).read_text())
    name = Path(evidence["source"]).name
    if not audit.require(name in bodies, f"annotated evidence has an unknown source: {name}"):
        return {"routines": 0, "windows": 0}
    raw = bodies[name]["raw"]
    body = bodies[name]["body"]
    audit.require(evidence["sha256"] == sha256(raw), "annotated evidence source SHA256 mismatch")
    audit.require(number(evidence["wrapper_body_offset"]) == 4, "annotated evidence wrapper offset mismatch")
    audit.require(number(evidence["body_length"]) == len(body), "annotated evidence body length mismatch")
    audit.require(number(evidence["bank1_body_start"]) == BANK1_BODY_OFFSET, "annotated evidence bank1 body offset mismatch")
    audit.require(number(evidence["bank1_cpu_base"]) == BANK1_CPU_BASE, "annotated evidence bank1 CPU base mismatch")
    c_text = "\n".join(p.read_text() for p in sorted((root / "annotated").glob("*.c")))
    count = 0
    for routine in evidence["routines"]:
        function = routine["c_function"]
        definition = re.compile(r"\b" + re.escape(function) + r"\s*\([^;{}]*\)\s*\{", re.DOTALL)
        audit.require(definition.search(c_text) is not None, f"annotated C definition missing: {function}")
        audit.require(bool(routine["windows"]), f"annotated evidence windows missing: {function}")
        for part in routine["windows"]:
            start, end = number(part["body_start"]), number(part["body_end_exclusive"])
            data = bytes.fromhex(part["raw_hex"])
            audit.require(0 <= start < end <= len(body), f"invalid annotated evidence range: {function}")
            audit.require(end - start == len(data), f"annotated evidence window length mismatch: {function}")
            audit.require(body[start:end] == data, f"annotated evidence source bytes mismatch: {function}")
            if "sha256" in part:
                audit.require(part["sha256"] == sha256(data), f"annotated evidence window SHA256 mismatch: {function}")
            audit.require(number(part["file_start"]) == start + 4, f"annotated evidence file offset mismatch: {function}")
            bank = number(part["bank"])
            cpu = number(part["cpu_start"])
            audit.require(bank in (0, 1), f"invalid annotated evidence bank: {function}")
            audit.require(mapped_offset(f"bank{bank}", cpu) == start, f"annotated evidence CPU mapping mismatch: {function}")
            count += 1
    return {"source": name, "routines": len(evidence["routines"]), "windows": count}


def check_memory_behavior(audit: Audit, root: Path) -> dict:
    result = subprocess.run([sys.executable, str(root / "annotated/verify_memory.py")],
                            capture_output=True, text=True, check=False)
    if not audit.require(result.returncode == 0, "memory instruction-oracle comparison failed:\n" + result.stderr):
        return {"passed": False}
    report = json.loads(result.stdout)
    audit.require(report["passed"] is True, "memory instruction-oracle comparison did not pass")
    audit.require(number(report["instruction_oracle_cases"]) == 6144, "memory instruction-oracle coverage mismatch")
    return report


def mapped_offset(view: str, cpu: int) -> int:
    return cpu + BANK1_BODY_OFFSET - BANK1_CPU_BASE if view == "bank1" and cpu >= BANK1_CPU_BASE else cpu


def add_range(audit: Audit, target: bytearray, start: int, length: int, label: str, *, disjoint: bool = True) -> None:
    if not audit.require(0 <= start < len(target) and 0 < length <= len(target) - start, f"invalid byte range: {label}"):
        return
    if disjoint:
        audit.require(not any(target[start : start + length]), f"overlapping byte ranges: {label}")
    target[start : start + length] = b"\x01" * length


MARKER = re.compile(
    r"/\* FUNCTION (\w+) \| CPU 0x([0-9a-fA-F]+) \| body 0x([0-9a-fA-F]+) \| file 0x([0-9a-fA-F]+)"
)
INSTRUCTION = re.compile(r"^([0-9a-fA-F]{4})\s+([0-9a-fA-F]{5})\s+([0-9a-fA-F]{5})\s+([0-9a-fA-F]{2,6})\s+(.+)$")
ARRAY = re.compile(
    r"(?:const\s+)?uint8_t\s+(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*=\s*\{([^}]*)\}\s*;",
    re.DOTALL,
)


def check_view(audit: Audit, image_dir: Path, view: str, body: bytes, expected: dict) -> dict:
    view_dir = image_dir / view
    mapped = body[:BANK1_BODY_OFFSET] if view == "bank0" else body[:BANK1_CPU_BASE] + body[BANK1_BODY_OFFSET:]
    label = f"{image_dir.name}/{view}"
    audit.require(expected["mapped_sha256"] == sha256(mapped), f"mapped SHA256 mismatch: {label}")
    audit.require(number(expected["mapped_length"]) == len(mapped), f"mapped length mismatch: {label}")
    functions = json.loads((view_dir / "functions.json").read_text())
    coverage = json.loads((view_dir / "coverage.json").read_text())
    completion = json.loads((view_dir / "export_complete.json").read_text())
    c_sources = {p.name: p.read_text() for p in view_dir.glob("*.c")}
    markers = {}
    for filename, text in c_sources.items():
        for match in MARKER.finditer(text):
            name, cpu, offset, file_offset = match.groups()
            audit.require(name not in markers, f"duplicate C function marker: {label}/{name}")
            markers[name] = (filename, int(cpu, 16), int(offset, 16), int(file_offset, 16))
    audit.require(len(functions) == number(expected["function_count"]), f"function count mismatch: {label}")
    audit.require(len(functions) == len(markers), f"C function marker count mismatch: {label}")
    completed = sum(bool(f["decompile_completed"]) for f in functions)
    audit.require(completed == number(expected["decompiled_count"]), f"decompiled count mismatch: {label}")
    audit.require(number(completion["functions"]) == len(functions), f"export completion function count mismatch: {label}")
    audit.require(number(completion["decompiled"]) == completed, f"export completion decompiled count mismatch: {label}")
    audit.require(completion["ghidra_version"] == expected["ghidra_version"], f"export tool version mismatch: {label}")
    seen_names = set()
    failures = []
    warning_count = 0
    warning_functions = 0
    for function in functions:
        name = function["name"]
        entry = number(function["entry_cpu_address"])
        offset = mapped_offset(view, entry)
        context = f"{label}/{name}"
        audit.require(name not in seen_names, f"duplicate function name: {context}")
        seen_names.add(name)
        audit.require(0 <= entry < len(mapped), f"function entry outside mapping: {context}")
        audit.require(view != "bank1" or entry >= BANK1_CPU_BASE, f"duplicate shared function in bank1: {context}")
        audit.require(number(function["body_offset"]) == offset, f"function body offset mismatch: {context}")
        audit.require(number(function["file_offset"]) == offset + 4, f"function file offset mismatch: {context}")
        audit.require(markers.get(name) == (function["code_path"], entry, offset, offset + 4), f"C function marker mismatch: {context}")
        text = c_sources.get(function["code_path"], "")
        marker_start = text.find(f"/* FUNCTION {name} |")
        marker_end = text.find("/* FUNCTION ", marker_start + 1)
        exported = text[marker_start : marker_end if marker_end >= 0 else len(text)]
        exported_warnings = [item.strip() for item in re.findall(r"/\* WARNING: (.*?)\*/", exported, flags=re.DOTALL)]
        audit.require(function["analysis_warnings"] == exported_warnings, f"C warning inventory mismatch: {context}")
        warning_count += len(exported_warnings)
        warning_functions += bool(exported_warnings)
        ranges = function["ranges"]
        audit.require(bool(ranges), f"function has no byte ranges: {context}")
        entry_in_range = False
        for part in ranges:
            start, length = number(part["cpu_start"]), number(part["length"])
            good = audit.require(0 <= start < len(mapped) and 0 < length <= len(mapped) - start, f"invalid function range: {context}")
            audit.require(number(part["body_start"]) == mapped_offset(view, start), f"function range offset mismatch: {context}")
            if good:
                audit.require(part["sha256"] == sha256(mapped[start : start + length]), f"function byte SHA256 mismatch: {context}")
                entry_in_range |= start <= entry < start + length
        audit.require(entry_in_range, f"entry outside function ranges: {context}")
        if function["decompile_completed"]:
            definition = re.compile(r"\b" + re.escape(name) + r"\s*\([^;{}]*\)\s*\{", re.DOTALL)
            audit.require(definition.search(exported) is not None, f"decompiled C definition missing: {context}")
            audit.require("DECOMPILATION FAILED:" not in exported, f"successful function has a failure marker: {context}")
        else:
            failures.append({"name": name, "warning": function.get("warning", "")})
            audit.require("DECOMPILATION FAILED:" in exported, f"decompilation failure absent from C: {context}")

    audit.require(number(completion["analysis_warning_count"]) == warning_count, f"export completion warning count mismatch: {label}")
    audit.require(number(expected["analysis_warning_count"]) == warning_count, f"manifest warning count mismatch: {label}")

    decoded_cpu = bytearray(len(mapped))
    decoded_body = bytearray(len(body))
    for part in coverage:
        start, length = number(part["cpu_start"]), number(part["length"])
        offset = number(part["body_start"])
        audit.require(offset == mapped_offset(view, start), f"coverage body offset mismatch: {label}")
        audit.require(view != "bank1" or start >= BANK1_CPU_BASE, f"shared bytes duplicated in bank1 coverage: {label}")
        add_range(audit, decoded_cpu, start, length, label)
        add_range(audit, decoded_body, offset, length, label)
    instruction_bytes = sum(decoded_cpu)
    audit.require(instruction_bytes == number(expected["instruction_bytes"]), f"instruction byte count mismatch: {label}")

    # Verify the assembly export itself, rather than trusting only range hashes.
    listed_cpu = bytearray(len(mapped))
    instruction_count = 0
    for line in (view_dir / "instructions.asm").read_text().splitlines():
        if not line.strip() or line.startswith(";"):
            continue
        match = INSTRUCTION.fullmatch(line)
        if not audit.require(match is not None, f"malformed instruction listing: {label}: {line}"):
            continue
        cpu_text, offset_text, file_text, hex_text, _ = match.groups()
        cpu, offset, file_offset = int(cpu_text, 16), int(offset_text, 16), int(file_text, 16)
        data = bytes.fromhex(hex_text)
        audit.require(1 <= len(data) <= 3, f"invalid 8051 instruction length: {label}/{cpu_text}")
        audit.require(offset == mapped_offset(view, cpu), f"instruction body offset mismatch: {label}/{cpu_text}")
        audit.require(file_offset == offset + 4, f"instruction file offset mismatch: {label}/{cpu_text}")
        audit.require(mapped[cpu : cpu + len(data)] == data, f"instruction bytes mismatch: {label}/{cpu_text}")
        add_range(audit, listed_cpu, cpu, len(data), f"{label}/{cpu_text}")
        instruction_count += 1
    audit.require(listed_cpu == decoded_cpu, f"instruction listing differs from coverage ranges: {label}")
    return {"functions": len(functions), "decompiled": completed, "decompile_failures": failures, "analysis_warning_count": warning_count, "functions_with_analysis_warnings": warning_functions, "instruction_count": instruction_count, "instruction_bytes": instruction_bytes, "decoded_body": decoded_body}


def check_unclassified(audit: Audit, image_dir: Path, body: bytes, covered: bytearray, expected_bytes: int) -> int:
    label = image_dir.name
    parts = json.loads((image_dir / "unclassified.json").read_text())
    text = (image_dir / "unclassified.c").read_text()
    arrays = {}
    # Remove comments so annotations cannot become initializer tokens.
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.DOTALL)
    for match in ARRAY.finditer(text):
        name, length_text, initializer = match.groups()
        length = number(length_text)
        tokens = [token.strip() for token in initializer.split(",") if token.strip()]
        values = [number(token) for token in tokens]
        if not audit.require(all(0 <= n <= 255 for n in values), f"invalid C byte initializer: {label}/{name}"):
            continue
        if not audit.require(0 < len(values) <= length, f"invalid C initializer length: {label}/{name}"):
            continue
        data = bytes(values) + bytes(length - len(values))
        audit.require(name not in arrays, f"duplicate C data array: {label}/{name}")
        arrays[name] = data
    audit.require(len(arrays) == len(parts), f"unclassified array count mismatch: {label}")
    total = 0
    seen_names = set()
    for part in parts:
        start, length = number(part["body_start"]), number(part["length"])
        name = part["c_name"]
        context = f"{label}/{name}"
        audit.require(name not in seen_names, f"duplicate unclassified record: {context}")
        seen_names.add(name)
        add_range(audit, covered, start, length, context)
        data = body[start : start + length]
        audit.require(part["sha256"] == sha256(data), f"unclassified byte SHA256 mismatch: {context}")
        audit.require(arrays.get(name) == data, f"C data array differs from source: {context}")
        total += length
    audit.require(total == expected_bytes, f"unclassified byte count mismatch: {label}")
    audit.require(all(covered), f"unaccounted body bytes: {label} ({covered.count(0)} bytes)")
    return total


def check_images(audit: Audit, root: Path, bodies: dict[str, dict], selected: set[str]) -> list[dict]:
    manifests = sorted((root / "images").glob("*/manifest.json"))
    audit.require(len(manifests) == len(selected), f"expected {len(selected)} selected image manifests, found {len(manifests)}")
    audit.require(selected.issubset(bodies), "selected images are absent from the provenance inputs")
    seen = set()
    results = []
    for path in manifests:
        manifest = json.loads(path.read_text())
        name = Path(manifest["source_file"]).name
        audit.require(name not in seen, f"duplicate source image manifest: {name}")
        seen.add(name)
        if not audit.require(name in bodies, f"manifest refers to an unknown source image: {name}"):
            continue
        source = bodies[name]
        body = source["body"]
        label = path.parent.name
        audit.require(manifest["source_sha256"] == sha256(source["raw"]), f"manifest source SHA256 mismatch: {label}")
        audit.require(manifest["body_sha256"] == sha256(body), f"manifest body SHA256 mismatch: {label}")
        audit.require(number(manifest["body_length"]) == len(body), f"manifest body length mismatch: {label}")
        layout = manifest["layout"]
        for key, expected in {"bank0_length": BANK1_BODY_OFFSET, "bank1_body_offset": BANK1_BODY_OFFSET, "bank1_cpu_base": BANK1_CPU_BASE, "bank1_length": len(body) - BANK1_BODY_OFFSET}.items():
            audit.require(number(layout[key]) == expected, f"unexpected mapping {key}: {label}")
        covered = bytearray(len(body))
        views = {}
        for view in ("bank0", "bank1"):
            result = check_view(audit, path.parent, view, body, manifest["views"][view])
            decoded = result.pop("decoded_body")
            audit.require(not any(a and b for a, b in zip(covered, decoded)), f"duplicate decoded byte between banks: {label}")
            covered = bytearray(a | b for a, b in zip(covered, decoded))
            views[view] = result
        unclassified = check_unclassified(audit, path.parent, body, covered, number(manifest["unclassified_bytes"]))
        results.append({"image": label, "source": name, "views": views, "unclassified_bytes": unclassified, "accounted_body_bytes": sum(covered)})
    audit.require(seen == selected, "exported image selection differs from the expected source selection")
    return results


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=DEFAULT_ROOT)
    parser.add_argument("--sources", type=Path, default=DEFAULT_SOURCES)
    parser.add_argument("--provenance", type=Path, default=REPO / "firmware/adt-ut3g-package.provenance.json")
    parser.add_argument("--image", action="append", help="expected source filename; repeat for each selected image (default: explicit PDX image)")
    parser.add_argument("--report", type=Path, help="write the complete audit report as JSON")
    args = parser.parse_args()
    audit = Audit()
    try:
        bodies = source_bodies(audit, args.sources, args.provenance)
        selected = set(args.image or [EXPLICIT_PDX_IMAGE])
        images = check_images(audit, args.root, bodies, selected)
        annotated = check_annotated_c(audit, args.root)
        evidence = check_annotated_evidence(audit, args.root, bodies)
        memory_evidence = check_annotated_evidence(audit, args.root, bodies, "memory_evidence.json")
        memory_behavior = check_memory_behavior(audit, args.root)
        report = {"passed": not audit.errors, "checks": audit.checks, "source_images": len(bodies), "images": images, "annotated_c": annotated, "annotated_evidence": evidence, "annotated_memory_evidence": memory_evidence, "annotated_memory_behavior": memory_behavior, "errors": audit.errors}
    except (OSError, ValueError, KeyError, TypeError) as error:
        audit.errors.append(str(error))
        report = {"passed": False, "checks": audit.checks, "errors": audit.errors}
    if args.report:
        args.report.write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    sys.exit(main())
