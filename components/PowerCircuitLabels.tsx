import {Fragment} from "react";

type PowerCircuitLabel = {
  component: string;
  pcbX: number;
  pcbY: number;
  pcbRotation?: number;
  anchorAlignment: "center_left" | "center_right";
  leader: [number, number][];
};

// Power-control part identified by its schematic reference.
export const powerCircuitLabels: PowerCircuitLabel[] = [
  {component: "R_PSU_ON", pcbX: 45.5, pcbY: 23.7, anchorAlignment: "center_right",
    leader: [[45.8, 23.7], [47.35, 23.7]]},
];

export function PowerCircuitLabels() {
  return <>{powerCircuitLabels.map(label => <Fragment key={label.component}>
    <silkscreentext text={label.component} pcbX={label.pcbX} pcbY={label.pcbY}
      pcbRotation={label.pcbRotation ?? 0} fontSize={0.8} anchorAlignment={label.anchorAlignment} layer="top"/>
    <silkscreenpath route={label.leader.map(([x, y]) => ({x, y}))}
      strokeWidth={0.15} layer="top"/>
  </Fragment>)}</>;
}
