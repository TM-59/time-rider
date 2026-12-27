// Words and pictures of the how-to-play page. The numbers come from src/courier.c (scripts/help-check.cjs compares them).
const SHIP = '#ffb36a';
const MARK = '#8fe39a';
const WORDS = '#e8ecff';
const FIRE = '#ffd76a';
/** @param {number} x @param {number} d 1 nose to the right, -1 nose to the left */
const rocket = (x, d) =>
  `<path d="M${x + 9 * d} 24l${-7 * d}-5h${-9 * d}v10h${9 * d}z" fill="${SHIP}"/>`;
/** @param {number} x @param {number} d */
const flame = (x, d) => `<path d="M${x - 7 * d} 20l${-9 * d} 4 ${9 * d} 4z" fill="${FIRE}"/>`;
const marker = `<circle cx="54" cy="24" r="7" fill="none" stroke="${MARK}" stroke-width="2.5"/>`;

export const icons = [
  `<rect x="8" y="7" width="48" height="17" rx="4" fill="none" stroke="${WORDS}" stroke-width="2"/><path d="M14 13h36M14 18h24" stroke="${WORDS}" stroke-width="2"/><rect x="14" y="28" width="36" height="8" rx="3" fill="${SHIP}"/>`,
  `${marker}${rocket(22, 1)}${flame(22, 1)}<path d="M18 10h18M31 6l5 4-5 4" fill="none" stroke="${WORDS}" stroke-width="2"/>`,
  `${marker}<path d="M6 34h40" stroke="${WORDS}" stroke-width="2"/><path d="M28 30v8" stroke="${FIRE}" stroke-width="3"/><path d="M14 8h28v12H26l-6 6v-6h-6z" fill="none" stroke="${WORDS}" stroke-width="2"/>`,
  `${marker}${rocket(34, -1)}${flame(34, -1)}<path d="M38 10H20M25 6l-5 4 5 4" fill="none" stroke="${WORDS}" stroke-width="2"/>`,
  `<circle cx="32" cy="22" r="14" fill="none" stroke="${MARK}" stroke-width="3"/>${rocket(32, 1)}`,
];

export const text = {
  ja: {
    goal: [
      'ロケットを操縦して、離れた目標の上でぴたりと止まる。',
      '物語「長いこだま」では、地球から星へ行って帰るまでの 5 つの区間を飛ぶ。',
    ],
    first: [
      '「物語「長いこだま」を飛ぶ」を押し、話を読んで答えを押す。',
      '「噴射」を押し続け、目標へ向かって速くする。',
      'オレンが「いま、反転」と言ったら手を離し、止まるまで「制動」を押し続ける。',
    ],
    loop: [
      '話を読み、答えを押す',
      '噴射して目標へ向かう',
      '反転の合図を待つ',
      '制動して速さを落とす',
      '目標の上に止まれば、次の区間へ',
    ],
    controls: [
      ['目標へ向かって速くする', 'W を押し続ける', '「噴射」を押し続ける(自由飛行では「加速」)'],
      ['ブレーキをかける', 'S を押し続ける', '「制動」を押し続ける(自由飛行では「減速」)'],
      ['一時停止・再開', 'P', '「一時停止」「再開」'],
      ['最初からやり直す', 'R', '「物語「長いこだま」を飛ぶ」'],
    ],
    lose: [
      'ゲームオーバーは無い。助けられた回数が「救助」に残る。',
      '目標を大きく行き過ぎると、船が迎えに来て止めてくれる。1 つの区間に 9 年より長くかかった時も同じ。そこから続ける。',
      '燃料が無くなると漂う。待てば救助が来て、燃料をくれる。',
      '何も保存しない。頁を閉じると最初からになる。',
    ],
    unique: [
      ['目標の上に止まる', '目標から 0.05 光年以内で、光の速さの 0.05 倍より遅くなる事。'],
      ['制動距離(表示)', '今から止まるのに要る距離。「目標まで」と同じになったら制動を始める。'],
      ['オレンのこだま', '地球の双子オレンからの声。反転する時を教えてくれる。'],
      ['船の時計・地球の時計', '速く飛ぶほど、船の時計は地球の時計より遅れる。'],
      ['光年', '光が 1 年で進む距離。'],
    ],
  },
  en: {
    goal: [
      'Fly a rocket to a far marker and stop right on it.',
      'The story, The Long Echo, takes you from Earth to a star and home again in five legs.',
    ],
    first: [
      'Press Fly The Long Echo, read the talk and press an answer.',
      'Hold Burn to speed up toward the marker.',
      'When Oren calls “turn now”, let go and hold Brake until you stop.',
    ],
    loop: [
      'Read the talk and press an answer',
      'Burn toward the marker',
      'Wait for the call to turn',
      'Brake to lose speed',
      'Stop on the marker and the next leg begins',
    ],
    controls: [
      ['Speed up toward the marker', 'Hold W', 'Hold Burn (Accelerate in free flight)'],
      ['Brake', 'Hold S', 'Hold Brake (Decelerate in free flight)'],
      ['Pause or resume', 'P', 'Pause or Resume'],
      ['Start over', 'R', 'Fly The Long Echo'],
    ],
    lose: [
      'There is no game over. Each time you are helped is counted under Rescues.',
      'Fly far past the marker and a tug comes to stop you. So does taking longer than 9 years on one leg. You go on from there.',
      'Without fuel you drift. Wait, and a rescue brings some.',
      'Nothing is saved. Closing the page starts the trip over.',
    ],
    unique: [
      [
        'On the marker',
        'Within 0.05 light-years of it and slower than 0.05 of the speed of light.',
      ],
      [
        'Brake distance (read)',
        'How far you need to stop. Start braking when it equals the distance to the marker.',
      ],
      ["Oren's echo", 'The voice of your twin on Earth. He tells you when to turn.'],
      [
        'Ship clock and Earth clock',
        'The faster you fly, the further the ship clock falls behind.',
      ],
      ['Light-year (ly)', 'How far light travels in one year.'],
    ],
  },
};
