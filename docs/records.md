# Spacetime Records and Evolving Title Banner

Relativity Rider stores persistent browser completion progress in `localStorage` under the
dedicated key `time-rider.records.v1`. The archive is purely a browser presentation layer: it
never mutates C solver state (`src/`), random draws, bench traces, or session walk-throughs.

## Storage & Redaction

- Key: `time-rider.records.v1` (`{ "version": 1, "unlocked": [...] }`)
- Corrupt or unavailable `localStorage` falls back cleanly to an empty in-memory record set.
- Unknown record IDs are preserved untouched on save and do not inflate completion counts.
- Every card has a picture (`collection.webp`, see `docs/art-direction.md`). A locked card shows the same picture as a solid
  black shape on light ground, with a small padlock, `???` and a
  non-spoiler hint; real titles and descriptions are excluded from the view model and DOM until
  unlocked. The two endings share a closed book as their shape until they are open.

## Shelves (16 Records)

### The Long Echo (10 records)

| ID             | Title                | Unlock condition                                                         |
| -------------- | -------------------- | ------------------------------------------------------------------------ |
| `leg-1`        | First Marker Reached | Clear leg 1 to the Gate (`cs.leg >= 1`).                                 |
| `leg-2`        | Supply Cache Loaded  | Clear leg 2 to the Depot (`cs.leg >= 2`).                                |
| `leg-3`        | Arrival at Kestrel   | Clear leg 3 to Kestrel Post (`cs.leg >= 3`).                             |
| `leg-4`        | Midway Buoy Touched  | Clear leg 4 to the Midway buoy (`cs.leg >= 4`).                          |
| `leg-5`        | Earth Pad Restored   | Clear leg 5 back to Earth (`cs.leg >= 5`).                               |
| `choice-calib` | Calibrated Dish      | Wait at the Gate for Oren's calibration echo (`cs.gate === 0`).          |
| `choice-press` | Straight Into Dust   | Depart past the Gate without calibrating (`cs.gate === 1`).              |
| `ending-wait`  | Tanker Clamp Held    | Reach Earth after waiting for the tanker at Kestrel (`cs.ending === 0`). |
| `ending-turn`  | Immediate Return     | Reach Earth after turning home right away (`cs.ending === 1`).           |
| `clean-run`    | Unbroken Echo        | Complete all five legs with zero rescues (`cs.failures === 0`).          |

### Spacetime Observatory (6 records)

| ID                 | Title           | Unlock condition                                                            |
| ------------------ | --------------- | --------------------------------------------------------------------------- |
| `flight-star`      | Twin Gap Proven | Arrive at rest on the 4.2 ly star in manual flight (`mode === 0`).          |
| `demo-flip`        | Symmetric Flip  | Complete the 1 g flip-and-burn preset (`mode === 1`).                       |
| `bh-rosette`       | Precessing Lap  | Track a bound particle through 2+ periapsis passages (`apses >= 2`).        |
| `bh-light-graze`   | Bent Starlight  | Watch a light ray deflect around the black hole and escape (`state === 2`). |
| `bh-light-capture` | Photon Horizon  | Watch a light ray fall inside the photon sphere (`state === 1`).            |
| `sky-ultra`        | Narrowed Cone   | Set the window view speed to `0.99 c` (`beta >= 0.99`).                     |

## Evolving Title Banner Stages

The title banner (`#title-hero`) lazily loads only the single active image for the player's
current completion percentage. Progression is conveyed implicitly through the banner artwork alone;
no stage number or stage name text is rendered on screen, in `aria-label`, or in `title`.

| Stage | Threshold | Image                   | Mood                 |
| ----- | --------- | ----------------------- | -------------------- |
| 0     | 0%        | `art/title-stage-0.jpg` | Deep Void            |
| 1     | 18%       | `art/title-stage-1.jpg` | Blue Pulsar Wake     |
| 2     | 45%       | `art/title-stage-2.jpg` | Violet Beacon        |
| 3     | 75%       | `art/title-stage-3.jpg` | Crimson-Amber Corona |
| 4     | 100%      | `art/title-stage-4.jpg` | Starlight Reunion    |

## Verification

```sh
make web
node scripts/records-test.mjs
npm run lint
npm run typecheck
```
