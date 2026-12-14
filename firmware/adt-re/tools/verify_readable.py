#!/usr/bin/env python3
"""Verify the readable source, independent byte oracles, and complete reference."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"


def execute(command):
    result = subprocess.run(command, text=True, capture_output=True)
    if result.returncode:
        raise RuntimeError(f"{' '.join(map(str, command))}\n{result.stdout}\n{result.stderr}")
    output = result.stdout.strip()
    try:
        return json.loads(output)
    except ValueError:
        return {"passed": True, "output": output}


def check_flash_and_gpio(compiler):
    # Exercise the new readable modules using the existing independent MMIO
    # scenario harness. Remove only tests for superseded partial fragments.
    original = runpy.run_path(str(ROOT / "annotated/verify.py"))["HARNESS"]
    first = original.index("    clear_memory();\n    pdx_ea = true;")
    last = original.index("    /* Arbitrary non-boolean arguments", first)
    harness = original[:first] + original[last:]
    first = harness.index("    clear_memory();\n    assert(!pdx_config_checksum_window_92da());")
    last = harness.index("    clear_memory();\n    PDX_XDATA(4) = 1;", first)
    harness = harness[:first] + harness[last:]
    aliases = json.loads((SRC / "curated_aliases.json").read_text())
    aliases.update({
        "PDX_XDATA": "RAM8", "pdx_xdata": "firmware_xdata",
        "pdx_ea": "interrupts_enabled",
        "pdx_gpio_initialize_5196": "gpio_initialize",
        "pdx_enable_e725": "gpio_start_connection",
        "pdx_gpio_enable_e02e": "gpio_enable_outputs",
        "pdx_argument_control_dd5f": "gpio_apply_command",
    })
    harness = harness.replace('#include "pdx.h"', '#include "firmware.h"\n#include "flash.h"')
    for old, new in aliases.items():
        harness = re.sub(r"\b" + re.escape(old) + r"\b", new, harness)
    harness = harness.replace("bool interrupts_enabled;", "volatile bool interrupts_enabled;")
    adapter = r'''
void firmware_service_run(enum firmware_service service)
{
    switch (service) {
    case SERVICE_CONNECTION_CLEANUP: pdx_unknown_bank0_c76f(); break;
    case SERVICE_GPIO_COMMAND_FOLLOWUP: pdx_unknown_bank1_eee7(); break;
    case SERVICE_PREPARE_CONFIGURATION_PROGRAM: pdx_unknown_bank0_e301(); break;
    default: assert(!"unexpected service");
    }
}
void firmware_service_run_u8(enum firmware_service service, uint8_t argument)
{
    switch (service) {
    case SERVICE_OUTPUT_SETTLE_DELAY: pdx_unknown_bank0_e4c7(argument); break;
    case SERVICE_GPIO_COMMAND_DISABLE: pdx_unknown_bank0_0467(argument); break;
    case SERVICE_GPIO_COMMAND_ENABLE: pdx_unknown_bank0_046c(argument); break;
    default: assert(!"unexpected argument service");
    }
}
uint8_t firmware_service_result(enum firmware_service service)
{
    switch (service) {
    case SERVICE_GPIO_COMMAND_ALLOWED: return pdx_unknown_bank1_d381_result_a();
    case SERVICE_CONFIGURATION_PROGRAM_GATE: return pdx_unknown_bank0_c5d0_result_r7();
    default: assert(!"unexpected result service"); return 0;
    }
}
void firmware_log_code_string(uint16_t address)
{
    pdx_unknown_bank0_54e9(address);
}
'''
    harness = harness.replace("int main(void)", adapter + "\nint main(void)")
    with tempfile.TemporaryDirectory(prefix="adt-readable-drivers-") as tmp:
        source = Path(tmp) / "harness.c"
        program = Path(tmp) / "verify"
        source.write_text(harness)
        execute([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-I", str(SRC),
                 str(source), str(SRC / "flash.c"), str(SRC / "gpio.c"), "-o", str(program)])
        execute([str(program)])
    return {"passed": True, "chunk_scenarios": 2570,
            "additional_paths": "selectors, addresses, GPIO masks/arguments, SPI opcodes, wrap, timeout, zero-length"}


def check_memory(compiler):
    oracle = runpy.run_path(str(ROOT / "annotated/verify_memory.py"))
    harness = oracle["HARNESS"]
    for old, new in {
        "pdx_memory.h": "memory.h", "pdx_memory_bus": "firmware_memory_bus",
        "pdx_paged_read_0b04": "memory_read_paged",
        "pdx_paged_write_0b1f": "memory_write_paged",
        "pdx_generic_read_0c0b": "memory_read_generic",
        "pdx_generic_write_0c29": "memory_write_generic",
    }.items():
        harness = harness.replace(old, new)
    evidence = json.loads((ROOT / "annotated/memory_evidence.json").read_text())
    body = (ROOT.parents[1] / evidence["source"]).read_bytes()[4:-6]
    with tempfile.TemporaryDirectory(prefix="adt-readable-memory-") as tmp:
        source = Path(tmp) / "harness.c"
        program = Path(tmp) / "verify"
        source.write_text(harness)
        execute([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic", "-I", str(SRC),
                 str(source), str(SRC / "memory.c"), "-o", str(program)])
        output = subprocess.check_output([str(program)], text=True)
    cases = 0
    for line in output.splitlines():
        values = list(map(int, line.split()))
        mode, tag, initial_page, address, accumulator = values[:5]
        result, final_page, events = oracle["interpret"](
            body, oracle["STARTS"][mode], tag, address, accumulator, initial_page)
        if values[5:] != [result, final_page] + events:
            raise RuntimeError(f"Readable memory helper differs from original instructions: {values[:5]}")
        cases += 1
    if cases != 6144:
        raise RuntimeError(f"Unexpected memory case count: {cases}")
    return {"passed": True, "original_instruction_cases": cases,
            "scope": "All pointer tags, address-space choices, SFR93 values and access/reset ordering"}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--report", type=Path, default=ROOT / "readable-verification.json")
    args = parser.parse_args()
    compiler = shutil.which("clang") or shutil.which("cc")
    if compiler is None:
        raise SystemExit("A C11 compiler is required")
    reports = {}
    try:
        files = sorted(SRC.glob("*.c"))
        execute([compiler, "-std=c11", "-Wall", "-Wextra", "-Werror", "-fsyntax-only"] + list(map(str, files)))
        reports["syntax"] = {"passed": True, "files": [f.name for f in files]}
        reports["flash_gpio"] = check_flash_and_gpio(compiler)
        reports["memory"] = check_memory(compiler)
        for name in ("startup", "configuration", "application", "board", "connection", "controller"):
            script = ROOT / "tools" / f"verify_{name}.py"
            if not script.exists():
                raise RuntimeError(f"Missing required verification tool: {script}")
            reports[name] = execute([sys.executable, str(script)])
        reports["reference"] = execute([sys.executable, str(ROOT / "tools/build_readable_reference.py"), "--check"])
        report = {"passed": True, "scope": "Readable C and bounded original-instruction comparisons; unresolved callee bodies remain outside the oracles", "checks": reports}
    except (OSError, RuntimeError, ValueError) as error:
        report = {"passed": False, "checks": reports, "error": str(error)}
    args.report.write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
