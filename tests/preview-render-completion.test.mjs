import assert from "node:assert/strict";
import {readFileSync} from "node:fs";
import {createRequire} from "node:module";
import {test} from "node:test";
import {patchRenderCompletion} from "../scripts/prepare-preview-runtime.mjs";

const source = readFileSync(createRequire(import.meta.url).resolve("tscircuit/browser"), "utf8");

function renderState(bundle) {
  const log = {progress: 0, eventsProcessed: 7000};
  const state = {active: true, progress: 0, running: true, effects: {}, writes: 0};
  const setProgress = value => { state.progress = value.progress; state.writes++; };
  const callback = (event, endMarker) => {
    const marker = `qe.on("${event}",`;
    const start = bundle.indexOf(marker) + marker.length;
    const end = bundle.indexOf(endMarker, start);
    assert.ok(start >= marker.length && end > start, `locate ${event} callback`);
    return new Function("Ge", "Te", "Ne", "Y", "E", "xE", "$Ar",
      `return (${bundle.slice(start, end)});`)(log, () => state.active, false, setProgress,
      update => { state.effects = update(state.effects); }, ["PcbTraceRender", "SimulationSpiceEngineRender"], 26);
  };
  const phase = callback("board:renderPhaseStarted", '),le==="render_log"');
  const startEffect = callback("asyncEffect:start", '),qe.on("asyncEffect:end"');
  const endEffect = callback("asyncEffect:end", ");let mt=[]");
  const completion = bundle.includes("Ge.completed=!0,Ge.progress=1")
    ? "Ge.completed=!0,Ge.progress=1,Ne||Y({...Ge}),I(!1)"
    : "Ge.progress=1,Ne||Y({...Ge}),I(!1)";
  assert.ok(bundle.includes(completion), "locate the actual completion sequence");
  const complete = () => new Function("Ge", "Ne", "Y", "I", completion)(
    log, false, setProgress, value => { state.running = value; });
  return {state, phase, startEffect, endEffect, complete};
}

const finalPhase = {phase: "SimulationSpiceEngineRender"};
const effect = {phase: "CadModelRender", componentDisplayName: "U1", effectName: "model"};

test("late worker callbacks cannot restore progress or async work after successful rendering", () => {
  for (const [bundle, patched] of [[source, false], [patchRenderCompletion(source), true]]) {
    const render = renderState(bundle);
    render.phase(finalPhase);
    render.complete();
    assert.equal(render.state.progress, 1);
    assert.equal(render.state.running, false);
    const writes = render.state.writes;
    // Separate Comlink ports can deliver these after the final result.
    render.phase(finalPhase);
    render.startEffect(effect);
    if (patched) {
      assert.equal(render.state.progress, 1);
      assert.equal(render.state.writes, writes);
      assert.deepEqual(render.state.effects, {});
    } else {
      assert.ok(render.state.progress < 1, "reproduce the stuck near-100% indicator");
      assert.equal(Object.keys(render.state.effects).length, 1);
    }
  }
});

test("active renders still report progress and track async work", () => {
  const render = renderState(patchRenderCompletion(source));
  render.phase(finalPhase);
  assert.ok(render.state.progress > 0 && render.state.progress < 1);
  render.startEffect(effect);
  assert.equal(Object.keys(render.state.effects).length, 1);
  render.endEffect(effect);
  assert.deepEqual(render.state.effects, {});
});

test("callbacks from superseded or unmounted renders do not update the current preview", () => {
  const render = renderState(patchRenderCompletion(source));
  render.startEffect(effect);
  const before = structuredClone(render.state.effects);
  render.state.active = false;
  render.phase(finalPhase);
  render.startEffect({...effect, effectName: "stale"});
  render.endEffect(effect);
  assert.equal(render.state.writes, 0);
  assert.deepEqual(render.state.effects, before);
});

test("render-completion patch is idempotent and rejects an unknown viewer", () => {
  const patched = patchRenderCompletion(source);
  assert.equal(patchRenderCompletion(patched), patched);
  assert.throws(() => patchRenderCompletion("unknown viewer"), /runtime changed/);
});
