// One page, one voice (#169): the pages of every scene, branch and ending in both languages. No browser.
//   node scripts/voices-test.mjs

import assert from 'node:assert/strict';
import { CAST, linesOf, NAMES, SCENES } from '../web/story.mjs';
import { PAGE_CHARS, pagesOf } from '../web/voices.mjs';

/** @param {string} words */
const bare = (words) => words.replace(/\s+/g, '');
/** Every path that changes the words: the readout calibrated or not, and the two endings. */
const PATHS = [0, 1].flatMap((ending) => [0, 1].map((calibrated) => ({ ending, calibrated })));
let total = 0,
  longest = 0;
for (const lang of /** @type {const} */ (['en', 'ja']))
  for (const s of SCENES) {
    const variants = new Map();
    for (const path of PATHS) {
      const lines = linesOf(s, path).map(([who, words]) => [who, words[lang]]);
      variants.set(JSON.stringify(lines), {
        lines,
        id: s.endings && path.ending ? `${s.id}-1` : s.id,
      });
    }
    for (const { lines, id } of variants.values()) {
      const note = s.note?.[lang],
        pages = pagesOf({ id, lines, note, result: s.endings ? 'last' : '' }, CAST, lang);
      total += pages.length;
      longest = Math.max(longest, pages.length);
      for (const [i, [who, line]] of lines.entries()) {
        const mine = pages.filter((page) => page.line === i);
        assert.equal(bare(mine.map((page) => page.text).join('')), bare(line), `${id}: ${line}`);
        for (const page of mine) {
          const at = `${lang} ${id}: ${page.text}`;
          assert.equal(page.who, who, at);
          assert.equal(page.kind === 'narrate', who === '', at);
          assert.equal(page.side === '', who === '', at);
          // Speech inside narration would leave a reader guessing whose words they are.
          if (!who) assert.doesNotMatch(page.text, /[“”"「」]/, at);
          assert(page.text.length <= PAGE_CHARS[lang] * 1.2, `too long, ${at}`);
        }
      }
      assert.equal(pages.filter((page) => page.kind === 'system').length, note ? 1 : 0);
      assert.equal(pages.at(-1)?.kind === 'result', Boolean(s.endings));
    }
  }
for (const lang of /** @type {const} */ (['en', 'ja']))
  assert.deepEqual(Object.keys(NAMES[lang]).sort(), Object.keys(CAST).sort());
assert.equal(
  pagesOf({ id: 'x', lines: [['', 'Hello.']], result: 'first' }, CAST, 'en')[0].kind,
  'result',
);
assert.throws(
  () => pagesOf({ id: 'x', lines: [['Nobody', 'Hello.']] }, CAST, 'en'),
  /not in the cast/,
);
process.stdout.write(`voices: ${total} pages, one voice each, at most ${longest} in a scene\n`);
