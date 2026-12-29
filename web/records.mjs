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
 * @property {string} icon
 */

/** @type {readonly { id: ShelfId }[]} */
export const SHELVES = [{ id: 'story' }, { id: 'observatory' }];

/** @type {readonly RecordDef[]} */
export const CATALOG = [
  { id: 'leg-1', shelf: 'story', icon: 'gate' },
  { id: 'leg-2', shelf: 'story', icon: 'depot' },
  { id: 'leg-3', shelf: 'story', icon: 'star' },
  { id: 'leg-4', shelf: 'story', icon: 'buoy' },
  { id: 'leg-5', shelf: 'story', icon: 'earth' },
  { id: 'choice-calib', shelf: 'story', icon: 'dish' },
  { id: 'choice-press', shelf: 'story', icon: 'dust' },
  { id: 'ending-wait', shelf: 'story', icon: 'clamp' },
  { id: 'ending-turn', shelf: 'story', icon: 'turn' },
  { id: 'clean-run', shelf: 'story', icon: 'seal' },
  { id: 'flight-star', shelf: 'observatory', icon: 'rocket' },
  { id: 'demo-flip', shelf: 'observatory', icon: 'flip' },
  { id: 'bh-rosette', shelf: 'observatory', icon: 'orbit' },
  { id: 'bh-light-graze', shelf: 'observatory', icon: 'bend' },
  { id: 'bh-light-capture', shelf: 'observatory', icon: 'hole' },
  { id: 'sky-ultra', shelf: 'observatory', icon: 'cone' },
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

/**
 * Pure geometric inline SVG glyph (no emoji, no external fonts).
 * @param {string} kind
 * @param {boolean} locked
 */
export function iconSvg(kind, locked) {
  const stroke = locked ? '#8d99b8' : '#7fd8ff';
  const accent = locked ? '#606c8a' : '#f2c14e';
  if (locked) {
    return `<svg viewBox="0 0 36 36" width="32" height="32" aria-hidden="true"><rect x="3" y="3" width="30" height="30" rx="7" fill="#12162d" stroke="#2f3866" stroke-width="1.5"/><path d="M13 17v-3.5a5 5 0 0 1 10 0V17" fill="none" stroke="${stroke}" stroke-width="2" stroke-linecap="round"/><rect x="10.5" y="16.5" width="15" height="11" rx="2.5" fill="#1b2242" stroke="${stroke}" stroke-width="1.8"/><circle cx="18" cy="21.5" r="1.6" fill="${accent}"/><path d="M18 23v2.4" stroke="${accent}" stroke-width="1.6" stroke-linecap="round"/></svg>`;
  }
  /** @type {Record<string, string>} */
  const shapes = {
    gate: `<path d="M11 26V12h14v14" fill="none" stroke="${stroke}" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"/><circle cx="18" cy="18" r="2.5" fill="${accent}"/>`,
    depot: `<rect x="10" y="12" width="16" height="12" rx="2" fill="none" stroke="${stroke}" stroke-width="2"/><path d="M14 16h8M14 20h5" stroke="${accent}" stroke-width="2" stroke-linecap="round"/>`,
    star: `<polygon points="18,9 20.5,15 27,15.5 22,19.8 23.5,26.2 18,22.8 12.5,26.2 14,19.8 9,15.5 15.5,15" fill="${accent}" stroke="${stroke}" stroke-width="1.2" stroke-linejoin="round"/>`,
    buoy: `<circle cx="18" cy="18" r="6" fill="none" stroke="${stroke}" stroke-width="2"/><circle cx="18" cy="18" r="2.2" fill="${accent}"/><path d="M18 8v4M18 24v4" stroke="${stroke}" stroke-width="1.8" stroke-linecap="round"/>`,
    earth: `<circle cx="18" cy="18" r="8" fill="none" stroke="${stroke}" stroke-width="2"/><ellipse cx="18" cy="18" rx="4" ry="8" fill="none" stroke="${accent}" stroke-width="1.5"/><path d="M10 18h16" stroke="${stroke}" stroke-width="1.5"/>`,
    dish: `<path d="M11 14a9 9 0 0 0 11 11" fill="none" stroke="${stroke}" stroke-width="2.2" stroke-linecap="round"/><path d="M18 18l5-5" stroke="${accent}" stroke-width="2" stroke-linecap="round"/><circle cx="24" cy="12" r="2" fill="${accent}"/>`,
    dust: `<path d="M9 22l18-8" stroke="${stroke}" stroke-width="2" stroke-linecap="round"/><circle cx="12" cy="13" r="1.6" fill="${accent}"/><circle cx="24" cy="23" r="1.6" fill="${accent}"/><circle cx="19" cy="11" r="1.4" fill="${accent}"/>`,
    clamp: `<path d="M10 14h6v8h-6M26 14h-6v8h6" fill="none" stroke="${stroke}" stroke-width="2" stroke-linejoin="round"/><circle cx="18" cy="18" r="2.2" fill="${accent}"/>`,
    turn: `<path d="M12 24V14a6 6 0 0 1 12 0v6" fill="none" stroke="${accent}" stroke-width="2.2" stroke-linecap="round"/><path d="M21 17l3 3 3-3" fill="none" stroke="${stroke}" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"/>`,
    seal: `<circle cx="18" cy="18" r="8.5" fill="none" stroke="${accent}" stroke-width="2"/><path d="M14 18.5l2.8 2.8L22.5 15" fill="none" stroke="${stroke}" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"/>`,
    rocket: `<path d="M18 9c4 3 5 7 5 12h-10c0-5 1-9 5-12Z" fill="none" stroke="${stroke}" stroke-width="2" stroke-linejoin="round"/><circle cx="18" cy="16" r="2" fill="${accent}"/><path d="M15 21l-2 5M21 21l2 5" stroke="${accent}" stroke-width="1.8" stroke-linecap="round"/>`,
    flip: `<path d="M10 23c2-9 6-9 8-14M18 9c2 5 6 5 8 14" fill="none" stroke="${stroke}" stroke-width="2" stroke-linecap="round"/><circle cx="18" cy="15" r="2.2" fill="${accent}"/>`,
    orbit: `<ellipse cx="18" cy="18" rx="9" ry="5" transform="rotate(-25 18 18)" fill="none" stroke="${stroke}" stroke-width="1.8"/><ellipse cx="18" cy="18" rx="9" ry="5" transform="rotate(25 18 18)" fill="none" stroke="${accent}" stroke-width="1.8"/><circle cx="18" cy="18" r="2.5" fill="#090c1a" stroke="${stroke}" stroke-width="1.4"/>`,
    bend: `<circle cx="18" cy="20" r="4" fill="#090c1a" stroke="${stroke}" stroke-width="1.8"/><path d="M8 14c5 0 7-4 10-4s6 5 10 9" fill="none" stroke="${accent}" stroke-width="2" stroke-linecap="round"/>`,
    hole: `<circle cx="18" cy="18" r="6.5" fill="#080a16" stroke="${accent}" stroke-width="2"/><path d="M9 12c4 1 6 3 7 6" fill="none" stroke="${stroke}" stroke-width="2" stroke-linecap="round"/>`,
    cone: `<path d="M10 18l16-8v16Z" fill="none" stroke="${stroke}" stroke-width="2" stroke-linejoin="round"/><circle cx="22" cy="18" r="2.2" fill="${accent}"/><circle cx="18" cy="16" r="1.4" fill="${accent}"/>`,
  };
  return `<svg viewBox="0 0 36 36" width="32" height="32" aria-hidden="true"><rect x="3" y="3" width="30" height="30" rx="7" fill="#171f42" stroke="#425492" stroke-width="1.5"/>${shapes[kind] ?? shapes.seal}</svg>`;
}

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
          icon: item.icon,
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
      stageLabel: dict.stages[stage] ?? '',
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
 *   stageNoteEl: HTMLElement,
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
    const dict = RECORDS_I18N[options.getLang()] ?? RECORDS_I18N.en;
    options.stageNoteEl.textContent = dict.stages[clamped] ?? '';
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
              <span class="trrec-stage">${vm.stageLabel}</span>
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
                    <div class="trrec-icon">${iconSvg(item.icon, !item.unlocked)}</div>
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
