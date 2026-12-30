# M4: a spacetime observatory with two foxes

2026-11-02. Direction: flat gouache children's-book style. A violet deep-sky painting sits behind
a darkened spacetime diagram; two fox characters carry the twin story: **Vela** rides the rocket
(orange suit, round helmet) and **Oren**, the twin, stays on Earth (glasses, knitted sweater).
Computed lines use the Okabe–Ito colour-blind-safe set: orange for the rocket's worldline, sky blue
for the light cone, yellow for the star, bluish green for Earth and reddish purple for the rocket's "now".

## Before and after

The terminal renderer draws the spacetime diagram as characters (`/` `\` light cone, `#` star,
`.` past worldline, `@` rocket) with no axis numbers or units. `docs/images/before-terminal.jpg`
captures the actual `--snapshot` output, which is still available, as are the GIF, CSV and SVG outputs.

The browser view draws the worldline computed by the same C model (WebAssembly) in the Earth frame,
with labelled axes (x in light-years, Earth time t in years), the light cone of the departure,
the star's worldline, the rocket's line of simultaneity, two clock cards and a "two clocks" chart.
The painting does not determine anything: it sits under a dark veil and the scene label says so.

## Generated assets: 7 generated, 3 accepted

Generator: Stable Diffusion 1.5 through stable-diffusion.cpp on the CPU of a local machine
(no API key, no paid service), 24 steps, CFG 7. Original designs; no third-party image, sound
or font files. Every generated image was inspected by eye before deciding.

Negative prompt for all: `text, letters, watermark, logo, signature, words, frame, border,
blurry, deformed, extra limbs, extra fingers, human, person`.

| Candidate | Seed, size  | Decision                                                                                                                                                                                                                                                                                                                |
| --------- | ----------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| bg-a      | 11, 768×448 | Rejected: calm, but pale border strips along the top and bottom edges and a washed-out lower half.                                                                                                                                                                                                                      |
| bg-b      | 23, 768×448 | **Accepted** as `assets/art/deep-sky.jpg`: swirling violet sky with a bright yellow glow and a small amber planet, dark horizon band. No text or marks. Resized to 1024×597, JPEG q84 (51,602 B). Drawn under a 69 % dark veil behind the diagram.                                                                      |
| rider-a   | 5, 448×448  | Rejected: empty visor (no face), and the suit carries flag-like and agency-like patches and a text-like badge.                                                                                                                                                                                                          |
| rider-b   | 17, 448×448 | **Accepted** as `assets/art/rider-portrait.png` (Vela): a red fox face clearly visible in a white helmet, orange suit, star field; one small dotted patch without text. Resized to 256×256 PNG (83,929 B). Drawn in the ship-clock card and as the marker on the rocket's current event.                                |
| rider-c   | 29, 448×448 | Rejected: two characters instead of one, the right one with malformed eyes.                                                                                                                                                                                                                                             |
| twin-a    | 7, 448×448  | Rejected: coherent knitted grey fox with glasses, but a long neck and a crochet texture that does not match Vela's flat style.                                                                                                                                                                                          |
| twin-b    | 19, 448×448 | **Accepted** as `assets/art/twin-portrait.png` (Oren): orange fox with round glasses, knitted sweater, plain teal background, no text. The paws at the bottom are soft and fuzzy but not malformed. Resized to 256×256 PNG (92,136 B). Drawn in the Earth-clock card and as the marker on Earth at the same Earth time. |

Background prompt: `wide gouache painting of deep space seen from a quiet observatory, a single
bright warm yellow star on the far right, a tiny pale blue planet on the far left, soft violet and
indigo nebula, dark empty band across the middle, calm, painterly texture, muted palette, original
design, no logos, no text`. The accepted image does not follow the layout literally (the glow is
left of centre, the planet is amber); it was kept because it has no border or marks and stays
quiet under the veil.

Rider prompt: `cute small fox astronaut pilot character, head and shoulders portrait, white round
space helmet with clear visor, orange fur, big friendly eyes, teal space suit collar, centered,
plain cream background, gouache children's book illustration, original design, no logos, no text`.

Twin prompt: `cute small old fox character with grey whiskers and round glasses, head and shoulders
portrait, knitted green sweater, gentle smile, centered, plain cream background, gouache children's
book illustration, original design, no logos, no text`. The accepted twin does not look old; the
page therefore calls Oren "the twin who stays on Earth", not an older fox.

## Evolving title-banner stages (`assets/art/title-stage-0.jpg` – `title-stage-4.jpg`)

Derived locally via Pillow relighting from the accepted gouache deep-sky painting
`assets/art/deep-sky.jpg` (no external assets, no API keys, no paid services). All five images
preserve the swirling nebula brushwork, distant planet, and horizon silhouette while advancing the
starlight and atmospheric glow across five cumulative Records milestones:

| Stage | Threshold | File                           | Visual mood                                                                          |
| ----- | --------- | ------------------------------ | ------------------------------------------------------------------------------------ |
| 0     | 0%        | `assets/art/title-stage-0.jpg` | Deep void: dimmed star core, slate-indigo nebula, dark quiet horizon.                |
| 1     | 18%       | `assets/art/title-stage-1.jpg` | Blue pulsar wake: electric cyan-blue core and planet rim waking over deep space.     |
| 2     | 45%       | `assets/art/title-stage-2.jpg` | Violet beacon: deep amethyst swirls with warm amber planet and golden starlight.     |
| 3     | 75%       | `assets/art/title-stage-3.jpg` | Crimson-amber corona: magenta-rose flare sweeping across both nebulae.               |
| 4     | 100%      | `assets/art/title-stage-4.jpg` | Starlight reunion: radiant golden-white light flooding the swirling sky and horizon. |

Only the single active stage image for the player's current completion ratio is fetched on startup;
later stages load lazily when unlocked.

## Limits

The foxes are decoration. Their markers sit on computed events (the rocket's current (x, t) and
Earth at the same Earth time); they add no physics. No human first-play evaluation, real
mobile-device test or real-GPU measurement. No publication or submission.

## The Long Echo: scene pictures and portraits (#169)

5 key scenes have a picture of their own; the gate and the depot keep the deep sky (`deep-sky.jpg`), and Vela and Oren speak with their accepted portraits. All are original designs made for this game with the open model FLUX.2 [klein] 4B
(Apache-2.0) from the prompts below. There is no reference image, no third-party material and no named style or work.
Scenes 1152 × 656, portraits 768 × 768, 4 steps. The outer 3 % was cut off, the scenes were saved as progressive JPEG and the portraits are 256 × 256 crops.

Every scene prompt starts with "Painterly gouache concept art illustration," and ends with "Main subject in the centre of the frame, wide cinematic composition, dark calm lower edge. No text, no letters, no logo, no border." The portrait prompts end with "Head and shoulders portrait, centred, face fills the frame, plain dark teal background, painterly gouache illustration, original character design. No text, no letters, no logo, no border."

| File in `assets/art/` | Shown in               | Prompt (the part of its own)                                                                                                                                                                                                                  | Seed |
| --------------------- | ---------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---- |
| `scene-pad.jpg`       | The pad under the dish | a small round-bodied white and orange rocket standing on a small launch pad beside a gigantic radio dish antenna at dusk, a small cottage with one lit window, violet sky with first stars                                                    | 41   |
| `scene-dust.jpg`      | Dust in the lane       | a small round-bodied white and orange rocket flying alone through a dense brown dust cloud in deep space, grains scraping its hull, the stars almost hidden, gloomy, danger                                                                   | 52   |
| `scene-star.jpg`      | Kestrel Post           | a lonely outpost of low metal huts on a frozen dark world under a dim red star, a few wooden crates on the ice, a broken greenhouse white with frost, sombre mood                                                                             | 41   |
| `scene-silence.jpg`   | The dish goes quiet    | sad quiet night, a gigantic radio dish antenna standing dark and switched off, tilted down, a small cottage behind it with one single lamp in the window, empty field, cold stars                                                             | 41   |
| `scene-home.jpg`      | Home, both endings     | a small round-bodied white and orange rocket landed on a small launch pad at early dawn, an unlit gigantic radio dish behind it, a small cottage with one warm lamp in the window, a fox in a long coat waiting on the grass seen from behind | 41   |
| `face-hask.jpg`       | Hask                   | a storybook badger with thick fluffy fur, white face with two broad black stripes over the eyes, small round ears, tired serious eyes, a heavy patched green winter parka with a wool scarf                                                   | 61   |

Each picture was opened at full size before it was taken: hands, faces, stray letters and broken shapes. Not used: the dust with seed 41 (the ship looks parked), the return with seed 52 (a round car instead of the rocket), an earlier portrait of Hask with seed 41 (a bare face that reads as a wound) and seed 62. A mark like a signature in the lower right of the silent dish was painted over with the grass beside it.

None of them is part of the first load. A scene asks for its picture when it opens, the picture fades in when it has arrived, and the words never wait for it.
With the pictures blocked, the scene reads on the plain panel (`make voices-smoke` reads a run that way too).

## Cards of the records page (#169)

`assets/art/collection.webp` holds one picture per record on a transparent ground: 6 columns by 3 rows of 176 by 132 pixels, in the order of `CATALOG` in `web/records.mjs`, then one closed book.
The figures are cut out of art that is already in this game: the rocket (`scene-pad.jpg`, `scene-dust.jpg`, `scene-home.jpg`), the huts of Kestrel (`scene-star.jpg`), Hask (`face-hask.jpg`), Oren and Vela (`twin-portrait.png`, `rider-portrait.png`). The other cards are vector drawings made by hand for this sheet. No model run and no third-party picture was added.
A locked card is the same cell painted black by the style sheet, on light ground. The two endings show the closed book until they are open, because their shape would tell the ending.
The sheet loads when the page opens, not at the start. The markup of a locked card names no file, no record and no title.
