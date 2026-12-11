import assert from "node:assert/strict";
import {test} from "node:test";
import {RootCircuit} from "tscircuit";
import {checkSchematicPlacement} from "@tscircuit/checks";
import {SlotPower, SlotPowerCostRouting} from "../components/SlotPower";
import {circuitGraph} from "../lib/circuit-graph.mjs";

test("slot power shows three MOSFET terminals without PCB route labels", async () => {
  const circuit = new RootCircuit({platform: {partsEngineDisabled: true, pcbDisabled: true}});
  // Include the board-level copper connections: they complete the 3.3 V RC
  // branches and previously reintroduced PCB route names into the schematic.
  circuit.add(<board><schematicsheet name="pcie"><SlotPower/></schematicsheet><SlotPowerCostRouting/></board>);
  await circuit.renderUntilSettled();
  const json = circuit.getCircuitJson();
  assert.deepEqual(json.filter(e => e.type.endsWith("_error")), []);
  assert.deepEqual(checkSchematicPlacement(json), []);
  for (const [name, count] of [["Q_SLOT_3V3", 5], ["Q_SLOT_12V", 8]]) {
    const component = json.find(e => e.type === "source_component" && e.name === name);
    const ports = json.filter(e => e.type === "source_port" && e.source_component_id === component.source_component_id);
    assert.equal(ports.length, count, "all package terminals remain in the netlist");
    const ids = new Set(ports.map(p => p.source_port_id));
    const visible = json.filter(e => e.type === "schematic_port" && ids.has(e.source_port_id));
    assert.deepEqual(visible.map(p => p.pin_number).sort((a, b) => a - b), [1, 4, 5]);
    assert.ok(visible.every(p => p.is_connected));
  }
  assert.ok(json.some(e => e.type === "source_trace" && e.name === "SP_12V_GATE_OFF"),
    "saved PCB paths retain their source trace names");
  assert.ok(!json.some(e => e.type.startsWith("schematic_") && /SP_(3V3|12V|HDDPC)/.test(e.text ?? "")),
    "PCB identifiers must not create labels or dangling label stubs");
  assert.deepEqual(json.filter(e => e.type === "schematic_net_label"), [],
    "local branches share wires instead of creating redundant anchored labels");
  const {net} = circuitGraph(json);
  const gate = net("Q_SLOT_3V3", "G");
  const source = net("Q_SLOT_3V3", "S");
  const drive = net("Q_SLOT_DRV_3V3", "D");
  for (const name of ["R_SLOT_GATE_3V3", "R_SLOT_GATE_3V3_B"]) {
    assert.equal(net(name, "pin1"), drive);
    assert.equal(net(name, "pin2"), gate);
  }
  for (const name of ["C_SLOT_GATE_3V3", "C_SLOT_GATE_3V3_B"]) {
    assert.equal(net(name, "pin1"), source);
    assert.equal(net(name, "pin2"), gate);
  }
  assert.equal(net("R_SLOT_OFF_3V3", "pin1"), source);
  assert.equal(net("R_SLOT_OFF_3V3", "pin2"), net("R_SLOT_OFF_3V3_B", "pin1"));
  assert.equal(net("R_SLOT_OFF_3V3_B", "pin2"), gate);
  assert.equal(new Set([source, gate, drive]).size, 3);
});
