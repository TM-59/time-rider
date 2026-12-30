// Persistent Records archive & 5-stage progress-evolving title banner for Relativity Rider.
// Pure DOM + localStorage layer: never touches C solver state, RNG, bench traces, or session coaches.
import { RECORDS_I18N } from './i18n.mjs';

export const STORAGE_KEY = 'time-rider.records.v1';

/** @typedef {'en' | 'ja'} Lang */
/** @typedef {'story' | 'observatory'} ShelfId */
/**
 * @typedef {object} RecordDef
 * @property {string} id
 * @property {ShelfId} shelf
 * @property {boolean} [sealed] its shape would tell how the story ends
 */

/** @type {readonly { id: ShelfId }[]} */
export const SHELVES = [{ id: 'story' }, { id: 'observatory' }];

/** @type {readonly RecordDef[]} */
export const CATALOG = [
  { id: 'leg-1', shelf: 'story' },
  { id: 'leg-2', shelf: 'story' },
  { id: 'leg-3', shelf: 'story' },
  { id: 'leg-4', shelf: 'story' },
  { id: 'leg-5', shelf: 'story' },
  { id: 'choice-calib', shelf: 'story' },
  { id: 'choice-press', shelf: 'story' },
  { id: 'ending-wait', shelf: 'story', sealed: true },
  { id: 'ending-turn', shelf: 'story', sealed: true },
  { id: 'clean-run', shelf: 'story' },
  { id: 'flight-star', shelf: 'observatory' },
  { id: 'demo-flip', shelf: 'observatory' },
  { id: 'bh-rosette', shelf: 'observatory' },
  { id: 'bh-light-graze', shelf: 'observatory' },
  { id: 'bh-light-capture', shelf: 'observatory' },
  { id: 'sky-ultra', shelf: 'observatory' },
];

const KNOWN_IDS = new Set(CATALOG.map((item) => item.id));

/** @type {readonly { stage: number, minPct: number, src: string }[]} */
export const TITLE_STAGES = [
  { stage: 0, minPct: 0, src: 'art/title-stage-0.jpg' },
  { stage: 1, minPct: 18, src: 'art/title-stage-1.jpg' },
  { stage: 2, minPct: 45, src: 'art/title-stage-2.jpg' },
  { stage: 3, minPct: 75, src: 'art/title-stage-3.jpg' },
  { stage: 4, minPct: 100, src: 'art/title-stage-4.jpg' },
];

/**
 * Compute integer completion percentage: 0 when empty, 100 only when all known records are unlocked,
 * and clamped to at most 99 whenever any single record remains locked.
 * @param {number} unlockedCount
 * @param {number} totalCount
 */
export function computePercent(unlockedCount, totalCount) {
  if (totalCount <= 0 || unlockedCount <= 0) return 0;
  if (unlockedCount >= totalCount) return 100;
  return Math.min(99, Math.max(1, Math.floor((unlockedCount * 100) / totalCount)));
}

/**
 * Determine the monotonic title stage index (0..4) for a given unlocked count.
 * @param {number} unlockedCount
 * @param {number} totalCount
 */
export function computeTitleStage(unlockedCount, totalCount = CATALOG.length) {
  const pct = computePercent(unlockedCount, totalCount);
  let stage = 0;
  for (const row of TITLE_STAGES) {
    if (pct >= row.minPct) stage = row.stage;
  }
  return stage;
}

/**
 * Parse stored JSON safely, preserving unknown IDs for forward compatibility.
 * @param {string | null | undefined} raw
 * @returns {string[]}
 */
export function parseStored(raw) {
  if (!raw || typeof raw !== 'string') return [];
  try {
    const parsed = JSON.parse(raw);
    const list = Array.isArray(parsed)
      ? parsed
      : parsed && typeof parsed === 'object' && Array.isArray(parsed.unlocked)
        ? parsed.unlocked
        : [];
    /** @type {string[]} */
    const out = [];
    const seen = new Set();
    for (const entry of list) {
      if (typeof entry !== 'string' || !entry || seen.has(entry)) continue;
      seen.add(entry);
      out.push(entry);
    }
    return out;
  } catch {
    return [];
  }
}

/**
 * Serialize unlocked IDs into the storage payload.
 * @param {readonly string[]} ids
 */
export function serializeStored(ids) {
  return JSON.stringify({ version: 1, unlocked: [...ids] });
}

/** The sheet of card pictures: one cell per record in the order of CATALOG, then the closed book that sealed cards share. */
const SHEET = { columns: 6, rows: 3 };
export const SEALED_CELL = CATALOG.length;

/**
 * Which cell of the sheet a card shows. A locked card shows the same cell painted black, and a card whose
 * shape would give the ending away shows the closed book until it is open.
 * @param {string} id
 * @param {boolean} unlocked
 */
export function cardCell(id, unlocked) {
  const at = CATALOG.findIndex((item) => item.id === id);
  return !unlocked && CATALOG[at].sealed ? SEALED_CELL : at;
}

/** @param {number} cell */
function cardArt(cell) {
  const x = ((cell % SHEET.columns) * 100) / (SHEET.columns - 1);
  const y = (Math.floor(cell / SHEET.columns) * 100) / (SHEET.rows - 1);
  return `<i class="trrec-shape" style="background-position:${x}% ${y}%"></i>`;
}

const PADLOCK =
  '<svg viewBox="0 0 20 20" width="20" height="20"><path d="M6 9V6.5a4 4 0 0 1 8 0V9" fill="none" stroke="currentColor" stroke-width="2"/><rect x="4" y="9" width="12" height="8" rx="2" fill="currentColor"/></svg>';

/**
 * Pure records store (works in Node tests and browser).
 * @param {Pick<Storage, 'getItem' | 'setItem'> | null} storage
 */
export function createRecordsStore(storage) {
  /** @type {string[]} */
  let storedIds = [];
  if (storage) {
    try {
      storedIds = parseStored(storage.getItem(STORAGE_KEY));
    } catch {
      storedIds = [];
    }
  }
  const unlockedSet = new Set(storedIds);
  /** @type {Set<() => void>} */
  const listeners = new Set();

  function persist() {
    if (!storage) return;
    try {
      storage.setItem(STORAGE_KEY, serializeStored(storedIds));
    } catch {
      // Storage disabled or quota exceeded; stay functional in memory.
    }
  }

  /** @param {string} id */
  function unlock(id) {
    if (!id || unlockedSet.has(id)) return false;
    unlockedSet.add(id);
    storedIds.push(id);
    persist();
    for (const fn of listeners) fn();
    return true;
  }

  /**
   * Evaluate live game snapshots and unlock any earned records.
   * @param {{
   *   story?: boolean,
   *   cs?: { leg: number, gate: number, ending: number, failures: number } | null,
   *   flight?: { mode: number, arrived: number | boolean } | null,
   *   bh?: { kind: number, state: number, apses: number } | null,
   *   sky?: { beta: number } | null,
   * }} snap
   */
  function sync(snap) {
    let changed = false;
    const { story, cs, flight, bh, sky } = snap;
    if (story && cs) {
      if (cs.leg >= 1) changed = unlock('leg-1') || changed;
      if (cs.leg >= 2) changed = unlock('leg-2') || changed;
      if (cs.leg >= 3) changed = unlock('leg-3') || changed;
      if (cs.leg >= 4) changed = unlock('leg-4') || changed;
      if (cs.leg >= 5) {
        changed = unlock('leg-5') || changed;
        if (cs.ending === 0) changed = unlock('ending-wait') || changed;
        if (cs.ending === 1) changed = unlock('ending-turn') || changed;
        if (cs.failures === 0) changed = unlock('clean-run') || changed;
      }
      if (cs.gate === 0) changed = unlock('choice-calib') || changed;
      if (cs.gate === 1) changed = unlock('choice-press') || changed;
    }
    if (!story && flight?.arrived) {
      if (flight.mode === 0) changed = unlock('flight-star') || changed;
      if (flight.mode === 1) changed = unlock('demo-flip') || changed;
    }
    if (bh) {
      if (bh.kind === 0 && bh.apses >= 2) changed = unlock('bh-rosette') || changed;
      if (bh.kind === 1 && bh.state === 2) changed = unlock('bh-light-graze') || changed;
      if (bh.kind === 1 && bh.state === 1) changed = unlock('bh-light-capture') || changed;
    }
    if (sky && sky.beta >= 0.989) {
      changed = unlock('sky-ultra') || changed;
    }
    return changed;
  }

  /**
   * Build the public, redaction-safe view model for a language.
   * Locked entries NEVER contain their real title or description.
   * @param {Lang} lang
   */
  function viewModel(lang) {
    const dict = RECORDS_I18N[lang] ?? RECORDS_I18N.en;
    const knownUnlocked = CATALOG.filter((item) => unlockedSet.has(item.id)).length;
    const total = CATALOG.length;
    const percent = computePercent(knownUnlocked, total);
    const stage = computeTitleStage(knownUnlocked, total);
    const stageMeta = TITLE_STAGES[stage] ?? TITLE_STAGES[0];
    const shelves = SHELVES.map((shelf) => {
      const items = CATALOG.filter((item) => item.shelf === shelf.id).map((item) => {
        const unlocked = unlockedSet.has(item.id);
        const text = dict.items[item.id];
        return {
          id: item.id,
          cell: cardCell(item.id, unlocked),
          unlocked,
          title: unlocked ? text.title : '???',
          body: unlocked ? text.desc : text.hint,
        };
      });
      return {
        id: shelf.id,
        title: dict.shelves[shelf.id],
        unlocked: items.filter((item) => item.unlocked).length,
        total: items.length,
        items,
      };
    });
    return {
      unlocked: knownUnlocked,
      total,
      percent,
      stage,
      stageCount: TITLE_STAGES.length,
      stageSrc: stageMeta.src,
      shelves,
    };
  }

  return {
    unlock,
    sync,
    viewModel,
    unlockedIds: () => storedIds.filter((id) => KNOWN_IDS.has(id)),
    rawStoredIds: () => [...storedIds],
    onChange: (/** @type {() => void} */ fn) => {
      listeners.add(fn);
      return () => listeners.delete(fn);
    },
  };
}

/**
 * Mount the Records modal and lazy-loaded 5-stage title banner in the browser.
 * @param {{
 *   getLang: () => Lang,
 *   heroEl: HTMLElement,
 *   artEl: HTMLElement,
 *   artNextEl: HTMLElement,
 *   buttons: HTMLButtonElement[],
 * }} options
 */
export function mountRecords(options) {
  let storage = null;
  try {
    storage = window.localStorage;
  } catch {
    storage = null;
  }
  const store = createRecordsStore(storage);
  let activeStage = -1;
  /** @type {number | null} */
  let previewStageIndex = null;
  let open = false;
  /** @type {HTMLElement | null} */
  let opener = null;

  const overlay = document.createElement('div');
  overlay.id = 'tr-records';
  overlay.className = 'trrec-overlay';
  overlay.setAttribute('role', 'dialog');
  overlay.setAttribute('aria-modal', 'true');
  overlay.setAttribute('aria-labelledby', 'trrec-heading');
  overlay.hidden = true;
  document.body.append(overlay);

  /** @param {number} idx @param {boolean} animate */
  function applyStage(idx, animate) {
    const clamped = Math.max(0, Math.min(TITLE_STAGES.length - 1, idx));
    const src = TITLE_STAGES[clamped].src;
    options.heroEl.dataset.stage = String(clamped);
    if (clamped === activeStage) return;
    if (!animate || activeStage < 0) {
      options.artEl.style.backgroundImage = `url("./${src}")`;
      options.artNextEl.classList.remove('fade-in');
      options.artNextEl.style.backgroundImage = '';
      activeStage = clamped;
      return;
    }
    options.artNextEl.style.backgroundImage = `url("./${src}")`;
    options.artNextEl.classList.add('fade-in');
    activeStage = clamped;
    window.setTimeout(() => {
      if (activeStage === clamped) {
        options.artEl.style.backgroundImage = `url("./${src}")`;
        options.artNextEl.classList.remove('fade-in');
      }
    }, 650);
  }

  function renderModal() {
    const lang = options.getLang();
    const dict = RECORDS_I18N[lang] ?? RECORDS_I18N.en;
    const vm = store.viewModel(lang);
    overlay.innerHTML = `
      <div class="trrec-card">
        <div class="trrec-head">
          <div class="trrec-title-wrap">
            <h2 id="trrec-heading" class="trrec-heading">${dict.title}</h2>
            <div class="trrec-meta">
              <strong class="trrec-pct">${vm.percent}%</strong>
              <span class="trrec-count">${vm.unlocked} / ${vm.total}</span>
            </div>
          </div>
          <button type="button" class="trrec-close">${dict.close}</button>
        </div>
        <div class="trrec-bar" aria-hidden="true"><i class="trrec-bar-fill" style="width:${vm.percent}%"></i></div>
        <div class="trrec-body">
          ${vm.shelves
            .map(
              (shelf) => `
            <section class="trrec-shelf">
              <div class="trrec-shelf-head">
                <h3 class="trrec-shelf-title">${shelf.title}</h3>
                <span class="trrec-shelf-count">${shelf.unlocked} / ${shelf.total}</span>
              </div>
              <div class="trrec-grid">
                ${shelf.items
                  .map(
                    (item) => `
                  <article class="trrec-item ${item.unlocked ? 'unlocked' : 'locked'}">
                    <div class="trrec-art" aria-hidden="true">${cardArt(item.cell)}${item.unlocked ? '' : PADLOCK}</div>
                    <div class="trrec-copy">
                      <h4 class="trrec-item-title">${item.title}</h4>
                      <p class="trrec-item-desc">${item.body}</p>
                    </div>
                  </article>`,
                  )
                  .join('')}
              </div>
            </section>`,
            )
            .join('')}
        </div>
      </div>`;
    const closeBtn = overlay.querySelector('.trrec-close');
    if (closeBtn instanceof HTMLButtonElement) closeBtn.onclick = closeModal;
  }

  function refresh() {
    const lang = options.getLang();
    const vm = store.viewModel(lang);
    const dict = RECORDS_I18N[lang] ?? RECORDS_I18N.en;
    for (const btn of options.buttons) {
      btn.textContent = `${dict.button} (${vm.percent}%)`;
      btn.setAttribute('aria-label', `${dict.button} ${vm.unlocked}/${vm.total}`);
    }
    const targetStage = previewStageIndex ?? vm.stage;
    applyStage(targetStage, previewStageIndex === null && activeStage >= 0);
    if (open) renderModal();
  }

  /** @param {HTMLElement | null} [trigger] */
  function openModal(trigger = null) {
    opener = trigger;
    open = true;
    renderModal();
    overlay.hidden = false;
    const closeBtn = overlay.querySelector('.trrec-close');
    if (closeBtn instanceof HTMLButtonElement) closeBtn.focus({ preventScroll: true });
  }

  function closeModal() {
    if (!open) return;
    open = false;
    overlay.hidden = true;
    if (opener) opener.focus({ preventScroll: true });
  }

  overlay.addEventListener('click', (event) => {
    if (event.target === overlay) closeModal();
  });
  document.addEventListener('keydown', (event) => {
    if (open && event.key === 'Escape') {
      event.preventDefault();
      closeModal();
    }
  });
  for (const btn of options.buttons) {
    btn.onclick = () => openModal(btn);
  }
  store.onChange(refresh);
  refresh();

  return {
    sync: store.sync,
    refresh,
    open: () => openModal(null),
    close: closeModal,
    view: () => {
      const vm = store.viewModel(options.getLang());
      return {
        ...vm,
        open,
        previewStage: (/** @type {number | null} */ idx) => {
          previewStageIndex = idx;
          if (idx === null) refresh();
          else applyStage(idx, false);
        },
      };
    },
  };
}
