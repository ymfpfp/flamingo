import type {Board} from "tscircuit";
import type {PcbSilkscreenGraphicBRep} from "circuit-json";

// Footprint-local centers, beside positive pin 1 and outside the package body.
// The reserve marks sit below the parts to clear the neighboring bulk cans.
const markOffsets: Record<string, {x: number; y: number}> = {
  "RYHV25V470UF10*10": {x: -5.95, y: 1.7},
  APXF6R3ARA331MF61G: {x: -4.2, y: 1.55},
  T520B337M2R5ATE009: {x: -1.75, y: -2.3},
};

// A filled 0.9 mm plus with 0.18 mm strokes, in clockwise contour order.
const plusOutline = [
  [-.09, .45], [.09, .45], [.09, .09], [.45, .09], [.45, -.09], [.09, -.09],
  [.09, -.45], [-.09, -.45], [-.09, -.09], [-.45, -.09], [-.45, .09], [-.09, .09],
];

export function addCapacitorPolarityMarkings(board: Board) {
  const {db} = board.root!;
  const sources = new Map(db.source_component.list()
    .filter(part => part.ftype === "simple_capacitor" && part.are_pins_interchangeable === false)
    .map(part => [part.source_component_id, part]));
  for (const part of db.pcb_component.list()) {
    const source = sources.get(part.source_component_id);
    if (!source) continue;
    const offset = markOffsets[source.manufacturer_part_number ?? ""];
    if (!offset || part.layer !== "top") throw new Error(`Define a top-side polarity mark for ${source.name}`);
    const angle = part.rotation * Math.PI / 180;
    const vertices = plusOutline.map(([x, y]) => ({
      x: part.center.x + (x + offset.x) * Math.cos(angle) - (y + offset.y) * Math.sin(angle),
      y: part.center.y + (x + offset.x) * Math.sin(angle) + (y + offset.y) * Math.cos(angle),
    }));
    const id = `capacitor_polarity_${part.pcb_component_id}`;
    if (db.pcb_silkscreen_graphic.get(id)) db.pcb_silkscreen_graphic.delete(id);
    const mark: PcbSilkscreenGraphicBRep = {
      type: "pcb_silkscreen_graphic",
      pcb_silkscreen_graphic_id: id,
      pcb_component_id: part.pcb_component_id,
      pcb_group_id: part.pcb_group_id,
      subcircuit_id: part.subcircuit_id,
      layer: "top",
      shape: "brep",
      brep_shape: {outer_ring: {vertices}, inner_rings: []},
    };
    db.pcb_silkscreen_graphic.insert(mark);
  }
}
