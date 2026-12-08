import type {AnyCircuitElement, PcbSilkscreenGraphicBRep, PcbSilkscreenPath, Point} from "circuit-json";
import type {Board} from "tscircuit";
import {getBoundsOfPcbElements} from "@tscircuit/circuit-json-util";
import {voltageRailLabels, type RailLabel} from "../components/VoltageRailLabels";

export const probePadGap = 0.2;
export const probeLeaderWidth = 0.15;
const arrowLength = 0.25;
const arrowHalfWidth = 0.1;

export function railProbeGeometry(json: AnyCircuitElement[], label: RailLabel) {
  const source = json.find(e => e.type === "source_component" && e.name === label.probe[0]);
  if (source?.type !== "source_component") throw new Error(`Missing probe component ${label.probe[0]}`);
  const port = json.find(e => e.type === "source_port" && e.source_component_id === source.source_component_id
    && e.port_hints?.includes(label.probe[1]));
  if (port?.type !== "source_port") throw new Error(`Missing probe pin ${label.probe.join(".")}`);
  const pcbPort = json.find(e => e.type === "pcb_port" && e.source_port_id === port.source_port_id);
  if (pcbPort?.type !== "pcb_port") throw new Error(`Missing PCB probe pin ${label.probe.join(".")}`);
  const pad = json.find(e => e.type === "pcb_smtpad" && e.pcb_port_id === pcbPort.pcb_port_id);
  if (pad?.type !== "pcb_smtpad" || pad.layer !== "top" || pad.is_covered_with_solder_mask)
    throw new Error(`Probe requires an exposed top pad: ${label.probe.join(".")}`);
  const componentId = pad.pcb_component_id;
  if (!componentId) throw new Error(`Probe pad has no component: ${label.probe.join(".")}`);
  const b = getBoundsOfPcbElements([pad]);
  const offset = label.padOffset ?? 0;
  const tip: Point = label.padSide === "top_right"
    ? {x: b.maxX + probePadGap / Math.SQRT2, y: b.maxY + probePadGap / Math.SQRT2}
    : label.padSide === "top"
    ? {x: pcbPort.x + offset, y: b.maxY + probePadGap}
    : {x: label.padSide === "left" ? b.minX - probePadGap : b.maxX + probePadGap, y: pcbPort.y + offset};
  const route = label.leader.map(([x,y]) => ({x,y}));
  const previous = route[route.length - 1];
  const length = Math.hypot(tip.x - previous.x, tip.y - previous.y);
  if (length <= arrowLength) throw new Error(`Probe arrow needs a longer final approach: ${label.rail}`);
  const dx = (tip.x - previous.x) / length, dy = (tip.y - previous.y) / length;
  const base = {x: tip.x - dx * arrowLength, y: tip.y - dy * arrowLength};
  const vertices = [tip,
    {x: base.x + dy * arrowHalfWidth, y: base.y - dx * arrowHalfWidth},
    {x: base.x - dy * arrowHalfWidth, y: base.y + dx * arrowHalfWidth}];
  return {pad, componentId, sourcePortId: port.source_port_id, tip, vertices, route: [...route, base]};
}

export function addRailProbeArrows(board: Board) {
  const {db} = board.root!;
  const json = db.toArray();
  for (const label of voltageRailLabels) {
    const {pad, componentId, route, vertices} = railProbeGeometry(json, label);
    const id = `rail_probe_${label.rail}`;
    if (db.pcb_silkscreen_path.get(id)) db.pcb_silkscreen_path.delete(id);
    const stem: PcbSilkscreenPath = {type: "pcb_silkscreen_path", pcb_silkscreen_path_id: id,
      pcb_component_id: componentId, pcb_group_id: pad.pcb_group_id,
      subcircuit_id: pad.subcircuit_id, layer: "top", route, stroke_width: probeLeaderWidth};
    db.pcb_silkscreen_path.insert(stem);
    if (db.pcb_silkscreen_graphic.get(id)) db.pcb_silkscreen_graphic.delete(id);
    const arrow: PcbSilkscreenGraphicBRep = {type: "pcb_silkscreen_graphic", pcb_silkscreen_graphic_id: id,
      pcb_component_id: componentId, pcb_group_id: pad.pcb_group_id,
      subcircuit_id: pad.subcircuit_id, layer: "top", shape: "brep",
      brep_shape: {outer_ring: {vertices}, inner_rings: []}};
    db.pcb_silkscreen_graphic.insert(arrow);
  }
}
