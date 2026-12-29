// Automated tests for Relativity Rider's Records catalog, redaction, persistence,
// 5-stage title progression, and real-WASM 100% (16/16) playthrough reachability.
// Run: node scripts/records-test.mjs
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import createRider from '../dist/physics.mjs';
import { RECORDS_I18N } from '../web/i18n.mjs';
import {
  CATALOG,
  cardCell,
  computePercent,
  computeTitleStage,
  createRecordsStore,
  parseStored,
  SEALED_CELL,
  STORAGE_KEY,
  TITLE_STAGES,
} from '../web/records.mjs';

const ROOT = join(fileURLToPath(new URL('.', import.meta.url)), '..');

function makeMemoryStorage(/** @type {Record<string, string>} */ initial = {}) {
  const map = new Map(Object.entries(initial));
  return {
    /** @param {string} k */
    getItem: (k) => (map.has(k) ? (map.get(k) ?? null) : null),
    /** @param {string} k @param {string} v */
    setItem: (k, v) => {
      map.set(k, v);
    },
  };
}

// 1. Catalog & localization completeness
assert.equal(CATALOG.length, 16, 'expected 16 records');
assert.equal(new Set(CATALOG.map((c) => c.id)).size, CATALOG.length, 'duplicate record ID');
assert.equal(TITLE_STAGES.length, 5, 'expected 5 evolving title stages');
for (const lang of /** @type {const} */ (['en', 'ja'])) {
  const dict = RECORDS_I18N[lang];
  assert(!('stages' in dict), `${lang}: unused stage text dictionary must be absent`);
  for (const item of CATALOG) {
    const copy = dict.items[item.id];
    assert(copy?.title && copy.desc && copy.hint, `${lang}: missing copy for ${item.id}`);
    assert(!copy.hint.includes(copy.title), `${lang}: hint leaks title for ${item.id}`);
    assert(!copy.hint.includes(copy.desc), `${lang}: hint leaks desc for ${item.id}`);
  }
}

// 2. Percent bounds (0%, any 1 missing <= 99%, 100%) and monotonic stages
assert.equal(computePercent(0, CATALOG.length), 0);
assert.equal(computePercent(CATALOG.length, CATALOG.length), 100);
for (let k = 1; k < CATALOG.length; k += 1) {
  const p = computePercent(k, CATALOG.length);
  assert(p >= 1 && p <= 99, `expected 1..99 for ${k}/${CATALOG.length}, got ${p}`);
}
let prevStage = 0;
for (let k = 0; k <= CATALOG.length; k += 1) {
  const st = computeTitleStage(k, CATALOG.length);
  assert(st >= prevStage, `non-monotonic stage at ${k}: ${st} < ${prevStage}`);
  prevStage = st;
}
assert.equal(computeTitleStage(0, CATALOG.length), 0);
assert.equal(computeTitleStage(CATALOG.length, CATALOG.length), TITLE_STAGES.length - 1);

// 3. Strict locked redaction & the shape of a locked card
{
  const fresh = createRecordsStore(makeMemoryStorage());
  for (const lang of /** @type {const} */ (['en', 'ja'])) {
    const vm = fresh.viewModel(lang);
    assert.equal(vm.percent, 0);
    assert.equal(vm.unlocked, 0);
    assert.equal(vm.stage, 0);
    assert(!('stageLabel' in vm), `${lang}: viewModel must not expose stage label text`);
    const serialized = JSON.stringify(vm);
    assert(
      !/(?:stage\s*\d|\u6bb5\u968e\s*\d|deep void|blue pulsar|violet beacon|crimson-amber|starlight reunion)/i.test(
        serialized,
      ),
      `${lang}: viewModel must not contain stage numbers or names`,
    );
    for (const item of CATALOG) {
      const copy = RECORDS_I18N[lang].items[item.id];
      assert(!serialized.includes(copy.title), `${lang}: locked viewModel leaked title ${item.id}`);
      assert(!serialized.includes(copy.desc), `${lang}: locked viewModel leaked desc ${item.id}`);
      const at = CATALOG.indexOf(item);
      assert.equal(cardCell(item.id, true), at, `${item.id}: an open card shows its own picture`);
      assert.equal(
        cardCell(item.id, false),
        item.id.startsWith('ending-') ? SEALED_CELL : at,
        `${item.id}: the shape of a locked card, and no shape for an ending`,
      );
    }
  }
}

// 4. Persistence: corrupt JSON fallback & unknown-ID preservation
assert.deepEqual(parseStored('not-json{{{'), []);
assert.deepEqual(parseStored(null), []);
{
  const storage = makeMemoryStorage({
    [STORAGE_KEY]: JSON.stringify({ version: 1, unlocked: ['leg-1', 'future-record-99'] }),
  });
  const store = createRecordsStore(storage);
  assert.equal(store.viewModel('en').unlocked, 1, 'unknown IDs must not inflate count');
  store.unlock('leg-2');
  const saved = parseStored(storage.getItem(STORAGE_KEY));
  assert(saved.includes('future-record-99'), 'unknown ID must be preserved on write');
  assert(saved.includes('leg-1') && saved.includes('leg-2'));
}

// 5. Real compiled WASM playthrough reaching 100% (16/16)
const wasmBinary = readFileSync(join(ROOT, 'dist', 'physics.wasm'));
const engine = await createRider({ wasmBinary });
const store = createRecordsStore(makeMemoryStorage());

/**
 * Fly all five legs of The Long Echo on the real C solver with chosen gate & star options.
 * @param {0 | 1} gateChoice
 * @param {0 | 1} turnChoice
 */
function playStoryRun(gateChoice, turnChoice) {
  engine._cw_reset();
  const readCs = () => ({
    v: engine._cw_value(3),
    leg: engine._cw_value(8),
    scene: engine._cw_value(9),
    failures: engine._cw_value(11),
    range: engine._cw_value(14),
    brake: engine._cw_value(15),
    gate: engine._cw_value(20),
    ending: engine._cw_value(24),
    held: engine._cw_value(29),
    holdNeed: engine._cw_value(30),
    drift: engine._cw_value(32),
  });

  for (let guard = 0; guard < 12000; guard += 1) {
    const cs = readCs();
    store.sync({ story: true, cs });
    if (cs.leg >= 5) return cs;
    if (cs.scene >= 0) {
      let opt = 0;
      if (cs.scene === 1) opt = gateChoice; // CS_GATE
      if (cs.scene === 4) opt = turnChoice; // CS_STAR
      assert.equal(engine._cw_answer(opt), 0, `scene ${cs.scene} answer ${opt}`);
      continue;
    }
    let cmd = 0;
    if (cs.drift > 0) {
      cmd = 0;
    } else if (cs.holdNeed > 0 && Math.abs(cs.range) < 0.049) {
      cmd = Math.abs(cs.v) > 0.002 ? 2 : 0;
    } else if (Math.abs(cs.v) < 0.005) {
      cmd = Math.abs(cs.range) > 0.02 ? 1 : 0;
    } else if (cs.v * cs.range < 0) {
      cmd = 2; // overshot: brake back to rest
    } else if (cs.brake >= Math.abs(cs.range) - 0.012) {
      cmd = 2; // braking distance reached
    } else if (Math.abs(cs.v) < 0.65) {
      cmd = 1; // gentle burn conserving fuel
    } else {
      cmd = 0; // coast
    }
    engine._cw_tick(1, cmd);
  }
  throw new Error('story run did not finish within guard limit');
}

// Route A: Calibrate at Gate + wait for tanker at Kestrel + 0 rescues
const runA = playStoryRun(0, 0);
assert.equal(runA.leg, 5);
assert.equal(runA.ending, 0);
assert.equal(runA.failures, 0);

// Route B: Press on at Gate + turn immediately at Kestrel
const runB = playStoryRun(1, 1);
assert.equal(runB.leg, 5);
assert.equal(runB.ending, 1);

// Observatory 01: manual star arrival + 1 g demo flip-and-burn
assert.equal(engine._rr_reset(0), 0);
engine._rr_thrust(1);
engine._rr_step(400);
engine._rr_thrust(-1);
engine._rr_step(400);
store.sync({
  story: false,
  flight: {
    mode: engine._rr_value(7),
    arrived: engine._rr_value(10),
  },
});

assert.equal(engine._rr_reset(1), 0);
while (!engine._rr_value(14)) engine._rr_step(100);
store.sync({
  story: false,
  flight: {
    mode: engine._rr_value(7),
    arrived: engine._rr_value(10),
  },
});

// Observatory 02: black-hole precessing rosette + bent light escape + light capture
assert.equal(engine._so_reset(0, 20.0, 4.2), 0);
for (let i = 0; i < 60 && engine._so_value(18) < 2; i += 1) engine._so_step(1000);
store.sync({
  bh: {
    kind: engine._so_value(0),
    state: engine._so_value(14),
    apses: engine._so_value(18),
  },
});

assert.equal(engine._so_reset(1, 30.0, 5.5), 0);
for (let i = 0; i < 40 && engine._so_value(14) === 0; i += 1) engine._so_step(500);
store.sync({
  bh: {
    kind: engine._so_value(0),
    state: engine._so_value(14),
    apses: engine._so_value(18),
  },
});

assert.equal(engine._so_reset(1, 30.0, 4.5), 0);
for (let i = 0; i < 40 && engine._so_value(14) === 0; i += 1) engine._so_step(500);
store.sync({
  bh: {
    kind: engine._so_value(0),
    state: engine._so_value(14),
    apses: engine._so_value(18),
  },
});

// Observatory 03: sky aberration at 0.99 c
assert.equal(engine._sv_reset(0.99), 0);
store.sync({ sky: { beta: engine._sv_value(0) } });

const finalVm = store.viewModel('en');
assert.equal(
  finalVm.unlocked,
  CATALOG.length,
  `expected ${CATALOG.length}/${CATALOG.length}, missing: ${CATALOG.filter(
    (c) => !store.unlockedIds().includes(c.id),
  )
    .map((c) => c.id)
    .join(', ')}`,
);
assert.equal(finalVm.percent, 100);
assert.equal(finalVm.stage, TITLE_STAGES.length - 1);

console.log(
  `PASS records: ${finalVm.unlocked}/${finalVm.total} catalog, bounds, redaction, persistence, 5 stages, real WASM 100%`,
);
