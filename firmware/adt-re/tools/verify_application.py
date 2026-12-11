#!/usr/bin/env python3
"""Compare readable application control flow with original bounded 8051 code.

Calls outside this test boundary use the same non-mutating traps on both sides.
The comparison covers known caller code, GPIO helpers, MMIO order, service-time
state, final RAM, and interrupt bits. It does not establish unknown callee code.
"""
from __future__ import annotations

import ctypes
import hashlib
import json
from pathlib import Path
import random
import re
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]
SOURCE = REPO / "outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin"
IRQ_NAMES = ("interrupts_enabled", "external_interrupt0_enabled", "external_interrupt1_enabled",
             "external_interrupt0_high_priority", "external_interrupt1_high_priority")
IRQ_BITS = {0xAF: 0, 0xA8: 1, 0xAA: 2, 0xB8: 3, 0xBA: 4}

HARNESS = r'''
#include "firmware.h"
#include "connection.h"
#include <stddef.h>
_Alignas(16) volatile uint8_t firmware_xdata[65536], firmware_idata[256];
volatile bool interrupts_enabled, external_interrupt0_enabled;
volatile bool external_interrupt1_enabled, external_interrupt0_high_priority;
volatile bool external_interrupt1_high_priority;
_Alignas(16) uint32_t trace_events[4096][4];
uint32_t trace_count;
uint8_t link_script[8], link_length, link_index, model_result;
static const uint16_t snapshot_addresses[] = { SNAPSHOT_ADDRESSES };
static uint32_t irq(void) {
    return interrupts_enabled | (external_interrupt0_enabled << 1) |
           (external_interrupt1_enabled << 2) | (external_interrupt0_high_priority << 3) |
           (external_interrupt1_high_priority << 4);
}
static uint32_t snapshot(void) {
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < sizeof snapshot_addresses / sizeof *snapshot_addresses; ++i)
        hash = (hash ^ firmware_xdata[snapshot_addresses[i]]) * 16777619u;
    hash = (hash ^ firmware_idata[0x6a]) * 16777619u;
    return (hash ^ irq()) * 16777619u;
}
static void record(unsigned kind, unsigned address, unsigned value, uint32_t state) {
    if (trace_count >= 4096) __builtin_trap();
    trace_events[trace_count][0] = kind; trace_events[trace_count][1] = address;
    trace_events[trace_count][2] = value; trace_events[trace_count][3] = state;
    ++trace_count;
}
uint8_t register_read(uint16_t address) {
    uint8_t value;
    if (address == 0x92f7 && link_length) {
        unsigned index = link_index < link_length ? link_index++ : link_length - 1;
        firmware_xdata[address] = link_script[index];
    }
    value = firmware_xdata[address];
    record(1, address, value, irq());
    return value;
}
void register_write(uint16_t address, uint8_t value) {
    firmware_xdata[address] = value;
    record(2, address, value, irq());
}
void firmware_service_run(enum firmware_service service) { record(3, service, 0, snapshot()); }
void board_initialize(void) { firmware_service_run(SERVICE_BOARD_INITIALIZATION); }
void firmware_service_run_u8(enum firmware_service service, uint8_t argument)
{ record(3, service, 0x10000u | argument, snapshot()); }
uint8_t firmware_service_result(enum firmware_service service)
{ record(3, service, 0x20000u | model_result, snapshot()); return model_result; }
struct connection_bus firmware_connection_bus;
uint8_t connection_poll_recovery(struct connection_bus *bus)
{ (void)bus; return firmware_service_result(SERVICE_RECOVERY_POLL); }
void firmware_log_code_string(uint16_t address) { record(4, address, 0, snapshot()); }
void begin_trace(void) { trace_count = 0; link_index = 0; }
'''


class Oracle:
    def __init__(self, body, xdata, idata, irq, script, result, addresses, services, stubs):
        self.body, self.xdata, self.idata = body, bytearray(xdata), bytearray(idata)
        self.irq, self.script, self.result = irq, script, result
        self.addresses, self.services, self.stubs = addresses, services, stubs
        self.trace = []
        self.link_index = 0
        self.accumulator = 0
        self.carry = False
        self.registers = [0] * 8
        self.dptr = 0
        self.stack = []
        self.bank = 0
        self.visited = set()

    def snapshot(self):
        value = 2166136261
        for address in self.addresses:
            value = ((value ^ self.xdata[address]) * 16777619) & 0xFFFFFFFF
        value = ((value ^ self.idata[0x6A]) * 16777619) & 0xFFFFFFFF
        return ((value ^ self.irq) * 16777619) & 0xFFFFFFFF

    def read(self, address):
        if address == 0x92F7:
            index = min(self.link_index, len(self.script)-1)
            self.xdata[address] = self.script[index]
            self.link_index += 1
        value = self.xdata[address]
        if address >= 0x8000:
            self.trace.append((1, address, value, self.irq))
        return value

    def write(self, address, value):
        self.xdata[address] = value & 255
        if address >= 0x8000:
            self.trace.append((2, address, value & 255, self.irq))

    def bit(self, address):
        if 0xE0 <= address <= 0xE7:
            return bool(self.accumulator & (1 << (address & 7)))
        if address == 0xD7:
            return self.carry
        return bool(self.irq & (1 << IRQ_BITS[address]))

    def invoke(self, bank, target):
        if target in self.stubs and bank == 0:
            bank, target = self.stubs[target]
            self.dptr = target
        service = self.services.get((bank, target))
        if service is not None:
            index, kind = service
            argument = self.result if kind == 2 else self.registers[7] if kind == 1 else 0
            self.trace.append((3, index, (kind << 16) | argument, self.snapshot()))
            if kind == 2:
                self.registers[7] = self.result
            return False
        self.stack.append((self.bank, self.pc))
        self.bank, self.pc = bank, target
        return True

    def execute(self, entry, stop=None):
        self.pc = entry
        for step in range(20000):
            if step and stop is not None and self.pc == stop and not self.stack:
                return
            offset = self.pc + (0x7F6B if self.bank and self.pc >= 0x8000 else 0)
            self.visited.add((self.bank, self.pc))
            opcode = self.body[offset]
            operand = self.body[offset+1:offset+3]
            self.pc += 1
            if opcode == 0x90:
                self.dptr = int.from_bytes(operand, "big"); self.pc += 2
            elif opcode == 0xE4:
                self.accumulator = 0
            elif opcode == 0xE0:
                self.accumulator = self.read(self.dptr)
            elif opcode == 0xF0:
                self.write(self.dptr, self.accumulator)
            elif opcode == 0xA3:
                self.dptr = (self.dptr + 1) & 0xFFFF
            elif opcode in (0x54, 0x44, 0x64, 0x74):
                value = operand[0]; self.pc += 1
                if opcode == 0x54: self.accumulator &= value
                elif opcode == 0x44: self.accumulator |= value
                elif opcode == 0x64: self.accumulator ^= value
                else: self.accumulator = value
            elif opcode == 0x04:
                self.accumulator = (self.accumulator + 1) & 255
            elif opcode == 0x14:
                self.accumulator = (self.accumulator - 1) & 255
            elif opcode == 0xC4:
                self.accumulator = ((self.accumulator << 4) | (self.accumulator >> 4)) & 255
            elif opcode == 0x13:
                old = self.accumulator
                self.accumulator = (old >> 1) | (int(self.carry) << 7)
                self.carry = bool(old & 1)
            elif opcode == 0xC3:
                self.carry = False
            elif 0xF8 <= opcode <= 0xFF:
                self.registers[opcode & 7] = self.accumulator
            elif 0xE8 <= opcode <= 0xEF:
                self.accumulator = self.registers[opcode & 7]
            elif 0x48 <= opcode <= 0x4F:
                self.accumulator |= self.registers[opcode & 7]
            elif 0x78 <= opcode <= 0x7F:
                self.registers[opcode & 7] = operand[0]; self.pc += 1
            elif opcode in (0xE6, 0xE7):
                self.accumulator = self.idata[self.registers[opcode & 1]]
            elif opcode in (0xF6, 0xF7):
                self.idata[self.registers[opcode & 1]] = self.accumulator
            elif opcode in (0xC2, 0xD2):
                mask = 1 << IRQ_BITS[operand[0]]; self.pc += 1
                self.irq = self.irq | mask if opcode == 0xD2 else self.irq & ~mask
            elif opcode in (0x60, 0x70, 0x80):
                displacement = operand[0] if operand[0] < 128 else operand[0]-256
                self.pc += 1
                if opcode == 0x80 or (self.accumulator == 0) == (opcode == 0x60):
                    self.pc = (self.pc + displacement) & 0xFFFF
            elif opcode in (0x20, 0x30):
                value = self.bit(operand[0]); self.pc += 2
                if value == (opcode == 0x20):
                    self.pc = (self.pc + (operand[1] if operand[1] < 128 else operand[1]-256)) & 0xFFFF
            elif opcode == 0xBF:
                value = self.registers[7]; self.pc += 2
                self.carry = value < operand[0]
                if value != operand[0]:
                    self.pc = (self.pc + (operand[1] if operand[1] < 128 else operand[1]-256)) & 0xFFFF
            elif opcode == 0x12:
                self.pc += 2
                self.invoke(self.bank, int.from_bytes(operand, "big"))
            elif opcode == 0x02:
                target = int.from_bytes(operand, "big")
                service = self.services.get((self.bank, target))
                if service is not None:
                    self.invoke(self.bank, target)
                    if not self.stack: return
                    self.bank, self.pc = self.stack.pop()
                else:
                    self.pc = target
            elif opcode == 0x22:
                if not self.stack: return
                self.bank, self.pc = self.stack.pop()
            else:
                raise AssertionError(f"Unsupported original opcode {opcode:02x} at bank{self.bank}:{self.pc-1:04x}")
        raise AssertionError("Original instruction oracle exceeded its bound")


def main():
    image = SOURCE.read_bytes(); body = image[4:-6]
    assert hashlib.sha256(image).hexdigest() == '8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982'
    service_records = json.loads((ROOT / "src/services.json").read_text())["services"]
    services = {}
    for service in service_records:
        name = service["service"]
        if name in ("SERVICE_RECOVERY_POLL", "SERVICE_GPIO_COMMAND_ALLOWED"):
            kind = 2
        elif name in ("SERVICE_DEFERRED_CONNECTION_EVENT", "SERVICE_CONTROLLER_MODE1_EVENT",
                      "SERVICE_OUTPUT_SETTLE_DELAY", "SERVICE_GPIO_COMMAND_DISABLE", "SERVICE_GPIO_COMMAND_ENABLE"):
            kind = 1
        else:
            kind = 0
        services.setdefault((service["bank"], service["cpu_address"]), (service["index"], kind))
    layout = json.loads((ROOT / "images/as_usb4_240129_00_00_00_pdx/manifest.json").read_text())["layout"]
    stubs = {row["cpu_address"]:(row["target_bank"], row["target_cpu_address"]) for row in layout["stubs"]}
    header = (ROOT / "src/platform.h").read_text()
    addresses = sorted(set(int(value,16) for value in re.findall(r"RAM_\w+\s*=\s*(0x[\da-fA-F]+)",header)))
    compiler = shutil.which("clang") or shutil.which("cc")
    if not compiler: raise SystemExit("C11 compiler required")
    windows = [("application",0x1FE7,0x2231),("shared_helpers",0x5242,0x5279),
               ("gpio_initialize",0x5196,0x51D0),("gpio_enable",0xE02E,0xE058),
               ("gpio_start",0xE725,0xE736),("gpio_disable",0xE4FB,0xE515),
               ("gpio_bit_helpers",0xBCB7,0xBCC5),("stop_recovery_timers",0xE5A7,0xE5BF)]
    evidence = {"source":str(SOURCE.relative_to(REPO)),"sha256":hashlib.sha256(image).hexdigest(),
                "scope":"Known application/GPIO control flow with identical non-mutating callee traps on both sides; board/connection bodies and CPU temporaries/call-stack writes excluded",
                "trapped_recovered_callees":[{"c_function":"board_initialize","bank":0,"cpu_address":0x4B7E},
                                             {"c_function":"connection_poll_recovery","bank":0,"cpu_address":0x8FFF}],
                "windows":[{"name":name,"bank":0,"cpu_start":start,"body_start":start,
                             "body_end_exclusive":end,"raw_hex":body[start:end].hex(' ')}
                           for name,start,end in windows]}
    cases = 0
    visited = set()
    with tempfile.TemporaryDirectory(prefix="pdx-application-") as directory:
        temp=Path(directory); harness=temp/'harness.c'; library=temp/'application.dylib'
        harness.write_text(HARNESS.replace('SNAPSHOT_ADDRESSES',','.join(hex(a) for a in addresses)))
        subprocess.run([compiler,'-std=c11','-Wall','-Wextra','-Werror','-shared','-fPIC',
                        '-I',str(ROOT/'src'),str(harness),str(ROOT/'src/main.c'),str(ROOT/'src/gpio.c'),
                        '-o',str(library)],check=True)
        model=ctypes.CDLL(str(library))
        for name in ('begin_trace','firmware_initialize','firmware_poll_once','gpio_initialize',
                     'gpio_enable_outputs','gpio_start_connection','gpio_disable_outputs'):
            getattr(model,name).argtypes=[]
            getattr(model,name).restype=None
        xdata=(ctypes.c_uint8*65536).in_dll(model,'firmware_xdata')
        idata=(ctypes.c_uint8*256).in_dll(model,'firmware_idata')
        traces=((ctypes.c_uint32*4)*4096).in_dll(model,'trace_events')
        count=ctypes.c_uint32.in_dll(model,'trace_count')
        flags=[ctypes.c_bool.in_dll(model,name) for name in IRQ_NAMES]
        script_target=(ctypes.c_uint8*8).in_dll(model,'link_script')
        script_length=ctypes.c_uint8.in_dll(model,'link_length')
        result_target=ctypes.c_uint8.in_dll(model,'model_result')
        for seed in range(600):
            rng=random.Random(0x24640000+seed)
            initial=bytearray(rng.randbytes(65536)); initial_idata=bytearray(rng.randbytes(256))
            for address in (0x0B27,0x0B2D,0x070D,0x07DB,0x0AE3,0x0B92,0x0B3D,0x05B5,0x0B2A):
                initial[address]=rng.randrange(2)
            initial[0x0A89]=seed%3; initial[0x0A2A]=4 if seed%5 else 0
            initial[0xCC5D]=seed%4; initial[0xCC1D]=(seed//4)%4
            initial[0x9101]=0x40 if seed%4==0 else 0
            initial[0x9091]=1 if seed%4==1 else 0
            initial[0x09A9]=(seed//7)%4
            initial_idata[0x6A]=11 if seed%3 else rng.randrange(256)
            scripts=([0xA0,0xA0,0xA0,0], [0x40,0xB0,0xB0,0],
                     [0xB0,0xB0,0xB0,0], [0x50,0x50])
            script=scripts[seed%4]; result=(seed//3)%2; irq=seed%32
            for function,entry,stop in [('firmware_initialize',0x1FE7,0x2032),
                                         ('firmware_poll_once',0x2032,0x2032),
                                         ('gpio_initialize',0x5196,None),
                                         ('gpio_enable_outputs',0xE02E,None),
                                         ('gpio_start_connection',0xE725,None),
                                         ('gpio_disable_outputs',0xE4FB,None)]:
                ctypes.memmove(xdata,bytes(initial),65536); ctypes.memmove(idata,bytes(initial_idata),256)
                for index,flag in enumerate(flags): flag.value=bool(irq&(1<<index))
                for index,value in enumerate(script): script_target[index]=value
                script_length.value=len(script); result_target.value=result
                model.begin_trace(); getattr(model,function)()
                observed=[tuple(traces[i]) for i in range(count.value)]
                oracle=Oracle(body,initial,initial_idata,irq,script,result,addresses,services,stubs)
                oracle.execute(entry,stop)
                visited.update(oracle.visited)
                label=f'{function} seed={seed}'
                if observed!=oracle.trace:
                    mismatch=next((i for i,(a,b) in enumerate(zip(observed,oracle.trace)) if a!=b),min(len(observed),len(oracle.trace)))
                    raise AssertionError(f'{label}: trace difference {mismatch}: C={observed[mismatch:mismatch+2]} 8051={oracle.trace[mismatch:mismatch+2]}')
                actual=bytes(xdata)
                if actual!=oracle.xdata:
                    mismatches=[(hex(i),a,b) for i,(a,b) in enumerate(zip(actual,oracle.xdata)) if a!=b]
                    raise AssertionError(f'{label}: XDATA differences {mismatches[:12]}')
                assert bytes(idata)[8:]==oracle.idata[8:],label+' IDATA mismatch'
                assert sum(int(flag.value)<<index for index,flag in enumerate(flags))==oracle.irq,label+' interrupt mismatch'
                cases+=1
    expected = set()
    listing = ROOT/'images/as_usb4_240129_00_00_00_pdx/bank0/instructions.asm'
    for line in listing.read_text().splitlines():
        try: address=int(line.split()[0],16)
        except (ValueError,IndexError): continue
        if 0x1FE7 <= address < 0x2231: expected.add((0,address))
    missing=sorted(address for bank,address in expected-visited)
    assert not missing, f'Application instruction entries not exercised: {missing}'
    evidence['behavior_cases']=cases
    evidence['verified_functions']=['firmware_initialize','firmware_poll_once','gpio_initialize',
                                    'gpio_enable_outputs','gpio_start_connection','gpio_disable_outputs']
    evidence['application_instruction_entries']=len(expected)
    evidence['unvisited_application_instruction_entries']=[f'0x{address:04x}' for address in missing]
    (ROOT/'src/main_evidence.json').write_text(json.dumps(evidence,indent=2)+'\n')
    print(json.dumps({'passed':True,'behavior_cases':cases,'source_windows':len(windows),
                      'seeded_scenarios':600,'application_instruction_entries':len(expected),
                      'unvisited_application_instruction_entries':evidence['unvisited_application_instruction_entries'],
                      'scope':evidence['scope']},indent=2))


if __name__=='__main__':
    main()
