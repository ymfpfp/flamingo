#!/usr/bin/env python3
"""Reproduce the bank-aware C reconstruction of the explicitly labelled PDX image."""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

from layout import analyze_body, unwrap_image

ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]
SOURCES = REPO / "outputs/pdx-firmware-research-2026-12-08/firmware"
PDX_IMAGE = "AS_USB4_240129_00_00_00  PDX.bin"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def write_json(path, data):
    path.write_text(json.dumps(data, indent=2) + "\n")


def preserve_unclassified(output, body, covered):
    """Preserve every byte outside decoded instructions, including possible code."""
    ranges = []
    source = ["/* Exact original bytes outside decoded instruction ranges.\n"
              " * These include tables, strings, padding, and possible undiscovered code.\n"
              " * Offsets refer to the unwrapped body (original file offset = body + 4). */\n"
              "#include <stdint.h>\n\n"]
    cursor = 0
    while cursor < len(body):
        if covered[cursor]:
            cursor += 1
            continue
        start = cursor
        while cursor < len(body) and not covered[cursor]:
            cursor += 1
        data = body[start:cursor]
        name = f"body_data_{start:05x}"
        ranges.append({"body_start": start, "length": len(data), "sha256": sha(data), "c_name": name})
        source.append(f"/* body 0x{start:05x}, file 0x{start + 4:05x}, {len(data)} bytes */\n")
        source.append(f"static const uint8_t {name}[{len(data)}] = {{")
        if not any(data):
            source.append("0};\n\n")
        else:
            source.append("\n")
            for row in range(0, len(data), 16):
                source.append("    " + ", ".join(f"0x{b:02x}" for b in data[row:row+16]) + ",\n")
            source.append("};\n\n")
    (output / "unclassified.c").write_text("".join(source))
    write_json(output / "unclassified.json", ranges)
    return sum(item["length"] for item in ranges)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ghidra", type=Path, default=Path("/opt/homebrew/opt/ghidra/libexec"))
    parser.add_argument("--source", type=Path, default=SOURCES / PDX_IMAGE)
    parser.add_argument("--work-dir", type=Path)
    args = parser.parse_args()
    source = args.source.resolve()
    provenance = json.loads((REPO / "firmware/adt-ut3g-package.provenance.json").read_text())
    known = {Path(i["archive_path"]).name: i["sha256"] for i in provenance["images"]}
    image = source.read_bytes()
    if sha(image) != known.get(source.name):
        raise SystemExit("Source does not match the recorded ADT package SHA-256")
    body = unwrap_image(image)
    layout = analyze_body(body)
    slug = re.sub(r"[^A-Za-z0-9]+", "_", source.stem).strip("_").lower()
    output = ROOT / "images" / slug
    output.mkdir(parents=True, exist_ok=True)
    work = args.work_dir or Path(tempfile.mkdtemp(prefix="flamingo-adt-re-"))
    work.mkdir(parents=True, exist_ok=True)
    java_user = work / "java-user"
    java_user.mkdir(exist_ok=True)
    env = os.environ.copy()
    # Keep Ghidra settings, caches, and projects in the temporary task directory.
    env["JAVA_TOOL_OPTIONS"] = (env.get("JAVA_TOOL_OPTIONS", "") +
        f" -Duser.home={java_user} -Djava.io.tmpdir={work} -Dapplication.cachedir={work / 'cache'}").strip()
    env["GHIDRA_HEADLESS_MAXMEM"] = "2G"
    layout_file = work / "layout.json"
    write_json(layout_file, layout)
    manifest = {
        "source_file": str(source.relative_to(REPO)),
        "source_sha256": sha(image), "source_size": len(image),
        "body_sha256": sha(body), "body_length": len(body), "body_file_offset": 4,
        "scope": "explicitly vendor-labelled PDX image only",
        "language": "8051:BE:16:default", "compiler_spec": "default",
        "tool": "Ghidra headless", "layout": layout, "views": {},
        "limitations": [
            "C output is analysis pseudocode, not a buildable firmware replacement.",
            "Original identifiers, types and custom Keil ABI are not fully recoverable.",
            "Synthetic bank calls retain explicit bank target metadata; no cross-image dependency is inferred.",
            "Switch successors are restored from validated compiler tables; case values remain in switch_tables.json.",
            "Undecoded bytes are preserved and can include additional undiscovered code.",
            "Static mapping does not establish boot-ROM behavior or hardware compatibility."
        ]
    }
    covered = bytearray(len(body))
    catalog = []
    for view in ("bank0", "bank1"):
        mapped = body[:layout["bank0_length"]] if view == "bank0" else (
            body[:layout["shared_length"]] + body[layout["bank1_body_offset"]:])
        raw = work / f"{view}.bin"
        raw.write_bytes(mapped)
        destination = output / view
        destination.mkdir(exist_ok=True)
        completion = destination / "export_complete.json"
        if completion.exists():
            completion.unlink()
        command = [str(args.ghidra / "support/analyzeHeadless"), str(work), f"adt_{view}",
                   "-import", str(raw), "-loader", "BinaryLoader", "-processor", "8051:BE:16:default",
                   "-noanalysis", "-max-cpu", "2", "-scriptPath", str(ROOT / "tools"),
                   "-postScript", "RecoverAdt.java", str(destination), view, str(layout_file),
                   "-log", str(work / f"{view}-analysis.log"),
                   "-scriptlog", str(work / f"{view}-script.log"), "-deleteProject"]
        print(f"Analyzing {source.name}: {view} (logs: {work})", flush=True)
        with (work / f"{view}-console.log").open("w") as log:
            subprocess.run(command, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
        # Ghidra can return success even when a post-script raises an exception.
        function_path = destination / "functions.json"
        if not function_path.exists() or not completion.exists():
            raise RuntimeError(f"Ghidra did not export {view}. Read {work / (view + '-console.log')}")
        functions = json.loads(function_path.read_text())
        coverage = json.loads((destination / "coverage.json").read_text())
        for item in coverage:
            start, length = item["body_start"], item["length"]
            covered[start:start + length] = b"\x01" * length
        manifest["views"][view] = {
            "mapped_sha256": sha(mapped), "mapped_length": len(mapped),
            "function_count": len(functions),
            "decompiled_count": sum(f["decompile_completed"] for f in functions),
            "instruction_bytes": sum(r["length"] for r in coverage),
            "confirmed_switch_tables": len(json.loads((destination / "switch_tables.json").read_text())),
            "analysis_warning_count": json.loads(completion.read_text())["analysis_warning_count"],
            "ghidra_version": json.loads(completion.read_text())["ghidra_version"]
        }
        catalog.extend({"view": view, "name": f["name"], "cpu_address": f"0x{f['entry_cpu_address']:04x}",
                        "body_offset": f"0x{f['body_offset']:05x}", "file_offset": f"0x{f['file_offset']:05x}",
                        "c_file": f"{view}/{f['code_path']}", "decompiled": f["decompile_completed"]}
                       for f in functions)
        print(f"  {manifest['views'][view]}", flush=True)
    manifest["unclassified_bytes"] = preserve_unclassified(output, body, covered)
    manifest["decoded_instruction_bytes"] = sum(covered)
    strings = []
    for match in re.finditer(rb"[\x20-\x7e]{5,}", body):
        if not any(covered[match.start():match.end()]):
            strings.append({"body_offset": match.start(), "file_offset": match.start()+4,
                            "text": match.group().decode("ascii")})
    write_json(output / "strings.json", strings)
    with (output / "functions.csv").open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=list(catalog[0]))
        writer.writeheader(); writer.writerows(catalog)
    write_json(output / "manifest.json", manifest)
    print(f"Export complete: {output}", flush=True)


if __name__ == "__main__":
    main()
