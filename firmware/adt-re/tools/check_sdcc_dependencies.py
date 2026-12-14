#!/usr/bin/env python3
"""Inventory source-recovery boundaries without compiling or accessing hardware.

This is a source inventory, not a C parser or a firmware-completeness test.
It scans the reviewed top-level C modules. The generated reference remains
analysis pseudocode, including functions with reviewed names.
"""

from __future__ import annotations

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"
NON_CODE = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')
FUNCTION = re.compile(
    r"(?m)^(?:[A-Za-z_]\w*[ \t*]+)+(?P<name>[A-Za-z_]\w*)"
    r"[ \t]*\([^;{}]*\)[ \t\r\n]*\{"
)
SERVICE_CALL = re.compile(
    r"\bfirmware_service_(?P<kind>run_u8|run|result)\s*\(\s*(?P<name>SERVICE_[A-Z0-9_]+)"
)
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
CALLBACK_CALL = re.compile(r"\bbus->([A-Za-z_]\w*)\s*\(")
STRUCT = re.compile(r"\bstruct\s+(\w+)\s*\{(.*?)\n\};", re.S)
CALLBACK = re.compile(r"\(\*(\w+)\)\s*\(([^;]*?)\)\s*;", re.S)

# These identify caller roles from the reviewed interfaces, not inferred
# physical protocol details. Connection timer delay is E736, not merely the
# already reviewed E457 timer-start routine.
CALLBACK_TARGETS = {
    "configuration_bus": {
        "execute_spi_command": [(0, 0xbd0b)],
        "configure_feature_zero": [(0, 0xdb30)],
        "configure_feature_two": [(1, 0xecd9)],
    },
    "connection_bus": {
        "set_gpio_enabled": [(0, 0xe725), (0, 0xe4fb)],
        "delay_timer": [(0, 0xe736)],
        "reset_connection_engine": [(0, 0xa8e2)],
        "set_discovery_mode": [(0, 0xcd24)],
        "prepare_discovery": [(0, 0xc492)],
        "enumerate_connections": [(0, 0xa165)],
        "probe_discovery_status": [(0, 0xc708)],
        "finish_discovery": [(0, 0xc567)],
        "cleanup_connections": [(0, 0xc76f)],
        "poll_probe_phase": [(0, 0xe19d)],
        "poll_ready_flag": [(0, 0xe5d7)],
        "begin_port_transition": [(0, 0xd988)],
        "apply_port_transition": [(0, 0x39a2)],
        "poll_check_phase": [(0, 0xaaa5)],
        "initialize_endpoint": [(1, 0x89db)],
        "complete_connection_group": [(0, 0xe6a3)],
        "publish_connection_group": [(0, 0x377a)],
    },
}
REVIEWED_ADAPTERS = {
    ("configuration_bus", "execute_spi_command"): ["spi_execute_command"],
    ("connection_bus", "set_gpio_enabled"): ["gpio_start_connection", "gpio_disable_outputs"],
}
MEMORY_INTERFACES = {"firmware_memory_bus", "firmware_startup_bus"}


def code_only(text: str) -> str:
    return NON_CODE.sub(lambda match: "".join("\n" if char == "\n" else " "
                                             for char in match.group()), text)


def line_number(text: str, offset: int) -> int:
    return text.count("\n", 0, offset) + 1


def location(path: Path, text: str, offset: int, function: str) -> dict:
    return {"file": str(path.relative_to(ROOT)), "line": line_number(text, offset),
            "function": function}


def reviewed_functions() -> tuple[dict, dict]:
    functions, hashes = {}, {}
    for path in sorted(SRC.glob("*.c")):
        original = path.read_text()
        hashes[str(path.relative_to(ROOT))] = hashlib.sha256(path.read_bytes()).hexdigest()
        text = code_only(original)
        for match in FUNCTION.finditer(text):
            start, depth, end = match.end(), 1, match.end()
            while depth:
                if end == len(text):
                    raise ValueError(f"Unclosed function in {path}")
                depth += (text[end] == "{") - (text[end] == "}")
                end += 1
            name = match["name"]
            if name in functions:
                # Static helper names can repeat in different source modules.
                key = f"{path.stem}:{name}"
            else:
                key = name
            body = text[start:end - 1]
            functions[key] = {
                "name": name, "file": str(path.relative_to(ROOT)),
                "line": line_number(text, match.start()),
                "_events": [], "_callback_calls": [],
            }
            events = functions[key]["_events"]
            for call in SERVICE_CALL.finditer(body):
                site = location(path, text, start + call.start(), name)
                events.append((call.start(), "service", call["name"], site | {"kind": call["kind"]}))
            for call in CALL.finditer(body):
                if re.search(r"(?:->|\.)\s*$", body[:call.start()]):
                    continue
                events.append((call.start(), "function", call[1],
                               location(path, text, start + call.start(), name)))
            for call in CALLBACK_CALL.finditer(body):
                functions[key]["_callback_calls"].append(
                    {"field": call[1]} | location(path, text, start + call.start(), name)
                )
            events.sort(key=lambda event: (event[0], event[1]))
    return functions, hashes


def catalogue_target(catalogue: dict, bank: int, address: int) -> dict:
    function = next((item for item in catalogue["functions"]
                     if item["view"] == f"bank{bank}" and item["cpu_address"] == address), None)
    target = {"bank": bank, "cpu_address": f"0x{address:04X}"}
    if function is not None:
        target.update({
            "reference_name": function["readable_name"],
            "reference_module": function["module"],
            "reference_name_status": function["name_status"],
            "recorded_instruction_bytes": sum(part["length"] for part in function["source_ranges"]),
            "direct_reference_callees": function["calls"],
            "reference_analysis_warnings": function["analysis_warnings"],
        })
    return target


def callback_interfaces(functions: dict, catalogue: dict) -> list:
    interfaces = []
    for path in sorted(SRC.glob("*.h")):
        original = path.read_text()
        text = code_only(original)
        for structure in STRUCT.finditer(text):
            fields = []
            for callback in CALLBACK.finditer(structure[2]):
                name = callback[1]
                key = structure[1], name
                targets = CALLBACK_TARGETS.get(structure[1], {}).get(name, [])
                adapter = REVIEWED_ADAPTERS.get(key, [])
                if targets:
                    kind = "reviewed_wrapper_needs_binding" if adapter else "vendor_operation_boundary"
                elif structure[1] in MEMORY_INTERFACES or (
                        structure[1] in {"configuration_bus", "connection_bus"}
                        and name in {"read8", "write8"}):
                    kind = "memory_instruction_binding"
                else:
                    kind = "unclassified_callback_boundary"
                fields.append({
                    "name": name, "kind": kind,
                    "line": line_number(text, structure.start(2) + callback.start()),
                    "targets": [catalogue_target(catalogue, bank, address) for bank, address in targets],
                    "reviewed_adapters": adapter,
                    "callsites": [site for function in functions.values()
                                  if Path(function["file"]).stem == path.stem
                                  for site in function["_callback_calls"] if site["field"] == name],
                })
            if fields:
                interfaces.append({"structure": structure[1], "header": str(path.relative_to(ROOT)),
                                   "fields": fields})
    return interfaces


def build_report() -> dict:
    catalogue_path = SRC / "reference/semantic_catalog.json"
    services_path = SRC / "services.json"
    catalogue = json.loads(catalogue_path.read_text())
    declared = json.loads(services_path.read_text())["services"]
    functions, hashes = reviewed_functions()
    by_name = {service["service"]: service for service in declared}
    if len(by_name) != len(declared):
        raise ValueError("Duplicate service names in services.json")
    uses = {name: [] for name in by_name}
    for function in functions.values():
        for _, kind, name, site in function["_events"]:
            if kind == "service":
                if name not in by_name:
                    raise ValueError(f"Live service call {name} has no services.json entry")
                uses[name].append(site)
    services = [
        {"name": service["service"], "index": service["index"],
         "target": catalogue_target(catalogue, service["bank"], service["cpu_address"]),
         "callsites": uses[service["service"]]}
        for service in declared
    ]

    # Traverse only reviewed direct calls. This is possible source order, not
    # a claim that conditional calls run on every boot or a full call graph.
    visited, boot_order = set(), []

    def visit(name: str, file: str | None = None) -> None:
        key = next((key for key, item in functions.items()
                    if item["name"] == name and (file is None or item["file"] == file)), None)
        if key is None:
            key = next((key for key, item in functions.items() if item["name"] == name), None)
        if key is None or key in visited:
            return
        visited.add(key)
        function = functions[key]
        for _, kind, target, site in function["_events"]:
            if kind == "service":
                if target not in [entry["name"] for entry in boot_order]:
                    service = by_name[target]
                    boot_order.append({"name": target, "callsite": site,
                                       "target": catalogue_target(catalogue, service["bank"], service["cpu_address"])})
            elif target not in {"firmware_service_run", "firmware_service_run_u8", "firmware_service_result"}:
                visit(target, function["file"])

    visit("firmware_initialize")
    interfaces = callback_interfaces(functions, catalogue)
    live = [service for service in services if service["callsites"]]
    hashes.update({str(path.relative_to(ROOT)): hashlib.sha256(path.read_bytes()).hexdigest()
                   for path in [services_path, catalogue_path, *sorted(SRC.glob("*.h"))]})
    return {
        "scope": "Reviewed-source dependency inventory; no compilation, hardware access, or firmware-completeness claim.",
        "summary": {
            "reviewed_c_modules": len(list(SRC.glob("*.c"))),
            "declared_service_names": len(services),
            "live_service_names": len(live),
            "live_distinct_service_targets": len({(item["target"]["bank"], item["target"]["cpu_address"]) for item in live}),
            "declared_without_reviewed_calls": [item["name"] for item in services if not item["callsites"]],
            "callback_interfaces": len(interfaces),
            "callback_fields": sum(len(interface["fields"]) for interface in interfaces),
            "reference_function_count": catalogue["function_count"],
            "reference_name_status_counts": dict(sorted(Counter(item["name_status"] for item in catalogue["functions"]).items())),
            "complete_bridge_image_established_by_this_audit": False,
        },
        "source_sha256": catalogue["source_sha256"],
        "input_file_sha256": dict(sorted(hashes.items())),
        "reviewed_modules": sorted(str(path.relative_to(ROOT)) for path in SRC.glob("*.c")),
        "service_boundaries": services,
        "callback_interfaces": interfaces,
        "cold_boot_possible_service_order": boot_order,
        "next_cold_boot_boundaries": boot_order[:3],
        "milestones": [
            {"name": "Hardware backend and reset", "exit_check": "SDCC reset enters reviewed C with real memory/register access and bounded stack use.",
             "interfaces": ["register_read/register_write", "XDATA/IDATA/CODE/page handling", "IE/IP bits", "reset and interrupt ABI", "bank/link placement"]},
            {"name": "Cold boot", "exit_check": "Implement and byte-check the nested startup and board dependencies before enabling interrupts.",
             "source_entry": "src/main.c:firmware_initialize", "queue": "next_cold_boot_boundaries"},
            {"name": "USB enumeration and event handling", "exit_check": "A source-built image enumerates with real control transfers and interrupt/event dispatch.",
             "entry_targets": [catalogue_target(catalogue, 0, address) for address in (0x0e9e, 0x454d, 0x48d3)],
             "limit": "These are IRQ/event entry points. Their complete USB dependency graph is not established by source labels."},
            {"name": "Connection discovery and PCIe device setup", "exit_check": "Recover and bind connection_bus operations, then verify the actual downstream link and device.",
             "source_entry": "src/connection.c:connection_poll_recovery", "queue": "callback_interfaces:connection_bus"},
            {"name": "NVMe storage and normal transfers", "exit_check": "Complete the storage command/data path and validate known device identity, capacity, and read contents.",
             "limit": "Neither powered-card presence nor named recovery phases prove this milestone. A full dependency list remains to be recovered."},
        ],
        "limits": [
            "Service counts are boundary names and targets, not remaining-function counts or a completion percentage.",
            "Reference name categories describe labels, not whether a body is source-buildable or semantically recovered.",
            "Callbacks can be primitive memory instructions, reviewed wrappers needing wiring, or unrecovered vendor operations; do not count them all as missing vendor functions.",
            "Cold-boot order traverses reviewed direct C calls only, including conditional paths; callback calls and raw decompiler edges are listed separately.",
            "No indirect-call completeness, target ABI correctness, hardware bindings, timing, or physical behavior is proved by this inventory.",
        ],
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, help="Write the complete JSON inventory to this explicit path")
    parser.add_argument("--summary", action="store_true", help="Print counts and the first cold-boot boundaries only")
    args = parser.parse_args()
    report = build_report()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + "\n")
    output = ({"summary": report["summary"], "next_cold_boot_boundaries": report["next_cold_boot_boundaries"]}
              if args.summary else report)
    print(json.dumps(output, indent=2))


if __name__ == "__main__":
    main()
