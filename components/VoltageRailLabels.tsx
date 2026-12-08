import {Fragment} from "react";

export type RailLabel = {
  voltage: string;
  rail: string;
  probe: [string, string];
  context?: string;
  pcbX: number;
  pcbY: number;
  pcbRotation?: number;
  anchorAlignment: "center" | "center_right";
  padSide: "left" | "right" | "top" | "top_right";
  padOffset?: number;
  leader: [number, number][];
};

// Captions retain schematic names; the probe pin is internal arrow metadata.
// addRailProbeArrows resolves the exposed pad after the final component moves.
export const voltageRailLabels: RailLabel[] = [
  {voltage: "3V3", rail: "VCCH", probe: ["Q_SLOT_3V3", "pin1"],
    pcbX: 23.45, pcbY: 69.4, anchorAlignment: "center_right", padSide: "left",
    leader: [[23.8,69.4],[24,70.725],[27.3,70.725],[27.3,70],[29.75,70]]},
  {voltage: "12V", rail: "V12V", probe: ["Q_SLOT_12V", "pin1"],
    pcbX: 23.45, pcbY: 57.3, anchorAlignment: "center_right", padSide: "left",
    leader: [[23.8,57.3],[24.8,55.1],[28.1,55.1],[28.1,60.7]]},
  {voltage: "5V", rail: "V5V", probe: ["C_VDD_CIN", "pin1"],
    pcbX: 51, pcbY: 57, anchorAlignment: "center_right", padSide: "right",
    leader: [[44.5,57],[41.4,57],[41.4,69.3],[39.3,69.3],[39.3,71.92],[38.2,71.92],[38.2,73.043]]},
  {voltage: "1.9V", rail: "VCCL", context: "VCCL_BUCK", probe: ["C_VCCL_COUT", "pin1"],
    pcbX: 23.45, pcbY: 82, anchorAlignment: "center_right", padSide: "top",
    leader: [[23.8,82],[23.8,80.68],[23.6,80.68],[23.6,79.7],[22.920002,79.7]]},
  {voltage: "1.13V", rail: "VDD", context: "VDD_BUCK", probe: ["C_VDD_COUT", "pin1"],
    pcbX: 20.5, pcbY: 87.1, pcbRotation: 90, anchorAlignment: "center", padSide: "top",
    leader: [[21.9,87.1],[23.8,87.1],[23.8,83.2],[27.8,83.2],[27.8,83.7],[31.2,83.7],[31.2,80.7],[32.520002,80.7]]},
  {voltage: "3V3", rail: "VCCA33", probe: ["C_VCCA33_9", "pin1"],
    pcbX: 51.1, pcbY: 85.8, pcbRotation: 90, anchorAlignment: "center", padSide: "top", padOffset: -0.35,
    leader: [[51.1,89.4],[51.1,91.7],[44.65,91.7]]},
  {voltage: "", rail: "USB_VBUS", probe: ["R_VBUS_TOP", "pin1"],
    pcbX: 23.45, pcbY: 98, anchorAlignment: "center_right", padSide: "top_right",
    leader: [[23.8,98],[23.8,102.4],[28.4,102.4],[28.4,105.1],[31.75,105.1],[31.75,106.15],[31.95,106.15],[31.95,109.2],[40.95,109.2],[40.95,105.075025],[39.65,105.075025]]},
  {voltage: "12V", rail: "SLOT_12V", probe: ["C134", "pin1"],
    pcbX: 17, pcbY: 118, pcbRotation: 90, anchorAlignment: "center", padSide: "left",
    leader: [[18.3,118]]},
  {voltage: "3V3", rail: "SLOT_3V3", probe: ["C135", "pin1"],
    pcbX: 37.4, pcbY: 113.2, anchorAlignment: "center", padSide: "left",
    leader: [[34.1,113.2],[32.4,113.2],[32.4,118]]},
];

export const railProbeFontSize = 0.65;

export function railProbeCaption(label: RailLabel) {
  return `${[label.voltage, label.context ?? label.rail].filter(Boolean).join(" ")}\n${label.probe[0]}`;
}

export function VoltageRailLabels() {
  return <>
    {voltageRailLabels.map(label => <Fragment key={label.rail}><silkscreentext
      text={railProbeCaption(label)} pcbX={label.pcbX} pcbY={label.pcbY}
      pcbRotation={label.pcbRotation ?? 0} fontSize={railProbeFontSize}
      anchorAlignment={label.anchorAlignment} layer="top"/></Fragment>)}
  </>;
}
