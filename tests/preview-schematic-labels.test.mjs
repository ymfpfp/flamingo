import assert from "node:assert/strict";
import {readFileSync} from "node:fs";
import {createRequire} from "node:module";
import {test} from "node:test";
import {patchEmbeddedCircuitWorker, patchSchematicTraceLabels} from "../scripts/prepare-preview-runtime.mjs";

const source = readFileSync(createRequire(import.meta.url).resolve("tscircuit/browser"), "utf8");
const workerPattern = /q4n=URL\.createObjectURL\(new Blob\(\[atob\("([A-Za-z0-9+/=]+)"\)/;
const decodeWorker = bundle => Buffer.from(bundle.match(workerPattern)[1], "base64").toString("utf8");
const worker = decodeWorker(source);

function getLabelResolver(bundle, isWorker) {
  const name = isWorker ? "getNetNameFromPorts" : "_Ne";
  const start = bundle.indexOf(`${name}=`);
  const end = bundle.indexOf(isWorker ? ",appendToMap=" : ",pHt=", start);
  assert.ok(start >= 0 && end > start, "locate the installed viewer's net-label resolver");
  return new Function(`const ${bundle.slice(start, end)};return ${name};`)();
}

function port(props) {
  const trace = {
    _parsedProps: props,
    _getSchematicNetLabelText() {
      return props.schDisplayLabel ?? props.displayName ?? props.name;
    },
  };
  return {_getDirectlyConnectedTraces: () => [trace], _getNetLabelText: () => "GND"};
}

test("browser and worker honor empty schematic labels without exposing PCB route names", () => {
  for (const [bundle, isWorker] of [[source, false], [worker, true]]) {
    const original = getLabelResolver(bundle, isWorker);
    const resolve = getLabelResolver(patchSchematicTraceLabels(bundle, {isWorker}), isWorker);
    const hidden = port({name: "SP_3V3_GATE_OFF", displayName: "Saved PCB route", schDisplayLabel: ""});
    assert.equal(original([hidden]).name, "Saved PCB route", "reproduce the bundled-core regression");
    assert.deepEqual(resolve([hidden]), {name: "GND", wasAssignedDisplayLabel: false});
    for (const [props, name] of [
      [{name: "SP_3V3_GATE_OFF"}, "SP_3V3_GATE_OFF"],
      [{name: "SP_3V3_GATE_OFF", displayName: "Gate"}, "Gate"],
      [{name: "SP_3V3_GATE_OFF", displayName: "Gate", schDisplayLabel: "Gate drive"}, "Gate drive"],
    ]) {
      assert.deepEqual(resolve([port(props)]), {name, wasAssignedDisplayLabel: true});
    }
    assert.deepEqual(resolve([hidden, port({schDisplayLabel: "Gate drive"})]),
      {name: "Gate drive", wasAssignedDisplayLabel: true});
  }
});

test("the served worker includes the schematic label fix and rejects changed runtimes", () => {
  const patchedWorker = decodeWorker(patchEmbeddedCircuitWorker(source));
  const resolve = getLabelResolver(patchedWorker, true);
  assert.equal(resolve([port({name: "SP_3V3_PARALLEL_GATE", schDisplayLabel: ""})]).name, "GND");
  for (const [bundle, isWorker] of [[source, false], [worker, true]]) {
    const patched = patchSchematicTraceLabels(bundle, {isWorker});
    assert.equal(patchSchematicTraceLabels(patched, {isWorker}), patched);
    assert.throws(() => patchSchematicTraceLabels("unknown runtime", {isWorker}), /runtime changed/);
  }
});
