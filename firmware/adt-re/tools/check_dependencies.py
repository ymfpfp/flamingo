#!/usr/bin/env python3
"""Record bounded, reproducible checks for dependencies between ADT images.

Reads binary and ZIP contents only. No vendor program is executed, and no
archive member is extracted to the filesystem.
"""

from __future__ import annotations

import argparse
import configparser
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import zipfile
import zlib

from layout import analyze_body, unwrap_image


ROOT = Path(__file__).resolve().parents[3]
DEFAULT_RESEARCH = ROOT / "outputs/pdx-firmware-research-2026-12-08"
DEFAULT_OUT = Path(__file__).resolve().parents[1] / "dependencies.json"
PDX_NAME = "AS_USB4_240129_00_00_00  PDX.bin"
ENCODINGS = ("ascii", "utf-16le", "utf-16be")
MAX_ARCHIVE_DEPTH = 4
MAX_MEMBER_BYTES = 64 * 1024 * 1024
MAX_READ_BYTES = 128 * 1024 * 1024


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def relative_path(path: Path) -> str:
    try:
        return path.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return str(path.resolve())


def all_offsets(data: bytes, needle: bytes) -> list[int]:
    matches = []
    cursor = 0
    while True:
        offset = data.find(needle, cursor)
        if offset < 0:
            return matches
        matches.append(offset)
        cursor = offset + 1


def decode_text(data: bytes) -> tuple[str, str]:
    for encoding in ("utf-8-sig", "gb18030"):
        try:
            return data.decode(encoding), encoding
        except UnicodeDecodeError:
            pass
    return data.decode("latin-1"), "latin-1"


def inspect_archive(path: Path) -> dict:
    archive_bytes = path.read_bytes()
    result = {
        "path": relative_path(path),
        "size_bytes": len(archive_bytes),
        "sha256": sha256(archive_bytes),
        "nested_archives": [],
        "firmware_members": [],
        "ini_files": [],
        "firmware_path_history": [],
        "execution": "No executable was run. ZIP members were read in memory only.",
    }
    read_bytes = 0

    def read_member(archive: zipfile.ZipFile, info: zipfile.ZipInfo) -> bytes:
        nonlocal read_bytes
        if info.file_size > MAX_MEMBER_BYTES:
            raise ValueError(f"ZIP member exceeds read limit: {info.filename}")
        read_bytes += info.file_size
        if read_bytes > MAX_READ_BYTES:
            raise ValueError("nested ZIP content exceeds total read limit")
        # ZipFile.read also checks the member's CRC.
        return archive.read(info)

    def walk(data: bytes, parent_parts: list[str], depth: int) -> None:
        if depth > MAX_ARCHIVE_DEPTH:
            raise ValueError("nested ZIP depth exceeds limit")
        with zipfile.ZipFile(io.BytesIO(data)) as archive:
            for info in sorted(archive.infolist(), key=lambda item: item.filename):
                if info.is_dir():
                    continue
                parts = parent_parts + [info.filename]
                source = "!/".join(parts)
                lower = info.filename.lower()
                if lower.endswith(".zip"):
                    nested = read_member(archive, info)
                    result["nested_archives"].append({
                        "member_path": source,
                        "member_path_parts": parts,
                        "sha256": sha256(nested),
                        "size_bytes": len(nested),
                    })
                    walk(nested, parts, depth + 1)
                elif lower.endswith(".bin"):
                    binary = read_member(archive, info)
                    result["firmware_members"].append({
                        "member_path": source,
                        "member_path_parts": parts,
                        "filename": Path(info.filename).name,
                        "sha256": sha256(binary),
                        "size_bytes": len(binary),
                    })
                elif lower.endswith(".ini"):
                    raw = read_member(archive, info)
                    text, encoding = decode_text(raw)
                    parser = configparser.ConfigParser(
                        interpolation=None, comment_prefixes=("#", ";", "//")
                    )
                    parser.optionxform = str
                    parser.read_string(text)
                    usb_fw = dict(parser.items("usb_fw")) if parser.has_section("usb_fw") else {}
                    config = dict(parser.items("usb_config")) if parser.has_section("usb_config") else {}
                    result["ini_files"].append({
                        "member_path": source,
                        "member_path_parts": parts,
                        "sha256": sha256(raw),
                        "encoding": encoding,
                        "usb_fw": usb_fw,
                        "image_slot_selection": {
                            key: config[key] for key in ("image0", "image1") if key in config
                        },
                        "main_firmware_enabled": usb_fw.get("fw_enable") == "1",
                        "extension_firmware_enabled": usb_fw.get("ext_fw_enable") == "1",
                        "pd_firmware_enabled": usb_fw.get("pd_fw_enable") == "1",
                        "mcu_firmware_enabled": usb_fw.get("mcu_fw_enable") == "1",
                    })
                elif lower.endswith("browsedbinpath.txt"):
                    raw = read_member(archive, info)
                    text, encoding = decode_text(raw)
                    result["firmware_path_history"].append({
                        "member_path": source,
                        "member_path_parts": parts,
                        "sha256": sha256(raw),
                        "encoding": encoding,
                        "lines": text.splitlines(),
                        "interpretation": "Saved file-picker history; it does not establish a dependency.",
                    })

    walk(archive_bytes, [], 0)
    return result


def inspect_image(path: Path, archived_names: list[str], expected_hash: str | None) -> tuple[dict, bytes]:
    image = path.read_bytes()
    body = unwrap_image(image)
    matches = []
    for name in archived_names:
        for encoding in ENCODINGS:
            for offset in all_offsets(image, name.encode(encoding)):
                matches.append({"filename": name, "encoding": encoding, "file_offset": offset})
    bin_markers = {
        encoding: all_offsets(image.lower(), ".bin".encode(encoding))
        for encoding in ENCODINGS
    }
    digest = sha256(image)
    report = {
        "filename": path.name,
        "source_path": relative_path(path),
        "sha256": digest,
        "provenance_sha256": expected_hash,
        "matches_provenance": expected_hash is not None and digest == expected_hash,
        "container": {
            "size_bytes": len(image),
            "length_prefix": struct.unpack_from("<I", image)[0],
            "body_size_bytes": len(body),
            "body_sha256": sha256(body),
            "body_offset": 4,
            "trailer_marker_hex": f"{image[-6]:02x}",
            "additive_checksum_hex": f"{image[-5]:02x}",
            "computed_additive_checksum_hex": f"{sum(body) & 0xff:02x}",
            "crc32_hex": f"{struct.unpack_from('<I', image, len(image) - 4)[0]:08x}",
            "computed_crc32_hex": f"{zlib.crc32(body):08x}",
            "length_marker_sum_and_crc_verified": True,
        },
        "archived_filename_scan": {
            "scope": "Exact full archived filenames, in every byte position of this whole image",
            "encodings": list(ENCODINGS),
            "names_checked": len(archived_names),
            "matches": matches,
        },
        "bin_extension_marker_offsets": bin_markers,
        "ascii_bin_strings": [
            {"file_offset": match.start(), "text": match.group().decode("ascii")}
            for match in re.finditer(rb"[ -~]{0,60}\.bin[ -~]{0,60}", image, re.I)
        ],
    }
    return report, body


def pdx_local_targets(body: bytes) -> dict:
    layout = analyze_body(body)
    targets = []
    for stub in layout["stubs"]:
        offset = stub["target_body_offset"]
        targets.append({
            "stub_cpu_address": stub["cpu_address"],
            "target_bank": stub["target_bank"],
            "target_cpu_address": stub["target_cpu_address"],
            "target_body_offset": offset,
            "target_file_offset": offset + 4,
            "inside_this_body": 0 <= offset < len(body),
            "first_target_byte_hex": f"{body[offset]:02x}",
            "first_target_byte_nonzero": body[offset] != 0,
        })
    return {
        "filename": PDX_NAME,
        "mapping_status": layout["mapping_status"],
        "bank0_length": layout["bank0_length"],
        "bank1_body_offset": layout["bank1_body_offset"],
        "bank1_cpu_base": layout["bank1_cpu_base"],
        "bank1_length": layout["bank1_length"],
        "thunk_count": len(targets),
        "counts_by_target_bank": {
            f"bank{bank}": sum(target["target_bank"] == bank for target in targets)
            for bank in (0, 1)
        },
        "all_thunk_targets_inside_this_body": all(t["inside_this_body"] for t in targets),
        "all_first_target_bytes_nonzero": all(t["first_target_byte_nonzero"] for t in targets),
        "targets": targets,
        "scope": (
            "Checks only the explicit contiguous bank-thunk table. It does not "
            "prove closure of every indirect transfer, absence of ROM calls, "
            "or compatibility with a physical board."
        ),
    }


def generate_report(source_dir: Path, archive_path: Path, provenance_path: Path) -> dict:
    provenance = json.loads(provenance_path.read_text())
    expected = {Path(item["archive_path"]).name: item["sha256"] for item in provenance["images"]}
    paths = sorted(source_dir.glob("*.bin"))
    names = [path.name for path in paths]
    if set(names) != set(expected):
        raise ValueError("source binary names differ from the package provenance inventory")
    images = []
    bodies = {}
    for path in paths:
        image, body = inspect_image(path, names, expected[path.name])
        images.append(image)
        bodies[path.name] = body
    archive = inspect_archive(archive_path)
    archive["provenance_sha256"] = provenance["archive_sha256"]
    archive["matches_provenance"] = archive["sha256"] == provenance["archive_sha256"]
    members = archive["firmware_members"]
    for image in images:
        matching_members = [
            member for member in members
            if member["filename"] == image["filename"]
        ]
        image["archive_members"] = matching_members
        image["matches_archive_member"] = bool(matching_members) and all(
            member["sha256"] == image["sha256"] for member in matching_members
        )
    pdx = pdx_local_targets(bodies[PDX_NAME])
    fw_configs = [entry for entry in archive["ini_files"] if entry["usb_fw"]]
    facts = {
        "image_count": len(images),
        "all_sources_match_provenance": all(image["matches_provenance"] for image in images),
        "all_sources_match_archive_members": all(image["matches_archive_member"] for image in images),
        "all_wrappers_verified": True,
        "archived_filename_matches_found": sum(
            len(image["archived_filename_scan"]["matches"]) for image in images
        ),
        "bin_extension_markers_found": sum(
            len(offsets) for image in images
            for offsets in image["bin_extension_marker_offsets"].values()
        ),
        "pdx_thunk_targets_resolve_inside_same_body": pdx["all_thunk_targets_inside_this_body"],
        "pdx_thunk_targets_have_nonzero_first_bytes": pdx["all_first_target_bytes_nonzero"],
        "all_packaged_usb_fw_configs_enable_one_main_file": bool(fw_configs) and all(
            entry["main_firmware_enabled"] and bool(entry["usb_fw"].get("fw_binary_name"))
            for entry in fw_configs
        ),
        "all_packaged_usb_fw_configs_disable_extra_firmware": bool(fw_configs) and all(
            all(entry["usb_fw"].get(key) == "0" for key in (
                "ext_fw_enable", "pd_fw_enable", "mcu_fw_enable"
            )) for entry in fw_configs
        ),
    }
    return {
        "schema_version": 1,
        "reproduce": "python3 firmware/adt-re/tools/check_dependencies.py",
        "scope": (
            "Static checks for links between the 18 archived update payloads. "
            "These checks do not establish complete runtime self-containment."
        ),
        "source_provenance": relative_path(provenance_path),
        "checked_archived_names": names,
        "facts": facts,
        "images": images,
        "pdx_local_bank_thunks": pdx,
        "archive": archive,
        "interpretation": [
            (
                "No exact archived filename or .bin marker was found in the checked binary encodings."
                if not facts["archived_filename_matches_found"] and not facts["bin_extension_markers_found"]
                else "Filename or .bin markers were found; inspect the per-image matches."
            ),
            (
                "All explicit PDX bank-thunk targets resolve to nonzero first bytes within that same body."
                if facts["pdx_thunk_targets_resolve_inside_same_body"] and facts["pdx_thunk_targets_have_nonzero_first_bytes"]
                else "The PDX thunk locality or nonzero-byte check failed; inspect the recorded targets."
            ),
            (
                "The saved tool settings select one main firmware file and disable extra firmware options."
                if facts["all_packaged_usb_fw_configs_enable_one_main_file"] and facts["all_packaged_usb_fw_configs_disable_extra_firmware"]
                else "Saved firmware selection settings differ; inspect the recorded INI sections."
            ),
            "When the recorded negative scans, locality checks, and single-file settings pass, they support treating these files as alternative update images, rather than linked code modules.",
            "The package contains separate same-date files explicitly named PDX and pd; those labels alone do not establish chip compatibility of later unsuffixed files.",
        ],
        "limits": [
            "Absence of filename strings does not rule out links encoded through addresses, indices, or another protocol.",
            "The thunk check covers a known table, not every indirect call or every hardware execution path.",
            "Boot ROM, board configuration, peripherals, and other external state may remain runtime dependencies.",
            "Saved INI settings and file-picker history describe packaged defaults; they do not prove every possible updater behavior.",
            "The pd_fw_enable setting is recorded literally; this check does not equate its meaning with the pd suffix on a main firmware filename.",
        ],
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sources", type=Path, default=DEFAULT_RESEARCH / "firmware")
    parser.add_argument("--archive", type=Path, default=DEFAULT_RESEARCH / "ADT_UT3G_ASM246xMPTool.zip")
    parser.add_argument("--provenance", type=Path, default=ROOT / "firmware/adt-ut3g-package.provenance.json")
    parser.add_argument("--out", type=Path, default=DEFAULT_OUT)
    args = parser.parse_args()
    report = generate_report(args.sources, args.archive, args.provenance)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n")
    print(json.dumps({"report": relative_path(args.out), "facts": report["facts"]}, indent=2))
    if not (
        report["archive"]["matches_provenance"]
        and report["facts"]["all_sources_match_provenance"]
        and report["facts"]["all_sources_match_archive_members"]
    ):
        raise SystemExit("source provenance checks failed; inspect the saved report")


if __name__ == "__main__":
    main()
