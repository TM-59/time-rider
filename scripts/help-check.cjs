// Compares the numbers and button names on the how-to-play page (web/help_text.mjs) with the game's sources.
// Run: node scripts/help-check.cjs
const assert = require('node:assert/strict');
const { readFileSync } = require('node:fs');
const { join } = require('node:path');

const root = join(__dirname, '..');
/** @param {string} file */
const read = (file) => readFileSync(join(root, file), 'utf8');
/** @param {string} name */
const constant = (name) => {
  const found = read('src/courier.c').match(new RegExp(`#define ${name}[\\s\\\\]+([0-9.]+)`));
  assert(found, `src/courier.c has no ${name}`);
  return String(Number(found[1]));
};

(async () => {
  const { text, icons } = await import('../web/help_text.mjs');
  const words = read('web/i18n.mjs') + read('web/story.mjs');
  for (const lang of /** @type {const} */ (['ja', 'en'])) {
    const page = JSON.stringify(text[lang]);
    for (const [name, unit] of [
      ['LEG_LIMIT', { ja: ' 年', en: ' years' }],
      ['CLEAR_X', { ja: ' 光年', en: ' light-years' }],
      ['CLEAR_V', { ja: ' 倍', en: ' of the speed of light' }],
    ])
      assert(
        page.includes(
          `${constant(/** @type {string} */ (name))}${/** @type {Record<string, string>} */ (unit)[lang]}`,
        ),
        `${lang}: ${name} is not on the page as it is in src/courier.c`,
      );
    assert.equal(text[lang].loop.length, icons.length, `${lang}: one picture per step`);
  }
  assert.match(read('src/courier.h'), /C_LEGS = 5/, 'the page says five legs');
  // Every button and label the page names must exist under that name in the dictionaries.
  for (const name of [
    '物語「長いこだま」を飛ぶ',
    '噴射',
    '制動',
    '加速',
    '減速',
    '救助',
    '制動距離(表示)',
    '目標まで',
    'オレンのこだま',
    'オレン「いま、反転」',
    'Fly The Long Echo',
    'Burn',
    'Brake',
    'Accelerate',
    'Decelerate',
    'RESCUES',
    'BRAKE DISTANCE (READ)',
  ])
    assert(words.includes(`'${name}'`), `no button or label is called ${name}`);
  console.log('PASS help page matches the game');
})();
