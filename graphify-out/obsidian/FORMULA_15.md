---
source_file: "docs/reports/FORMULA.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# FORMULA.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/FORMULA.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FORMULA.md) · 182 lines

Recent commits:

- 2026-12-08 · `9a4154103` · docs: the speed test on the RTX 5070 with both methods
- 2026-12-08 · `49678bade` · tests: the long run of milled_part is 98.4% exact by its formula, not 98.5%
- 2026-12-08 · `3c814be7e` · Report on the last 1% of the distances, and freeform design noted for M7
- 2026-12-07 · `fa6715c34` · Race again with designs answered by their formulas
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once

### Full text

#### The formula of a design on the GPU

2026-12-07, GTX 1080 and i7-8700K (8 threads). First part of "small changes, with a fixture"
(`TASKS.md`). The GPU runs the formula of a design itself. No table of faces and no bricks are made.

| Agreed mark | Result |
|---|---|
| Ready in under 47 ms, the time of the STEP version | 0.6 to 0.8 ms, the file read and compiled |
| No wrong answers | 0, against the table, at every point and tool place below |

##### Simulated toolpaths

1,000 toolpaths of 1,024 tool places each, a 6 mm ball-nosed tool in a holder (32 balls). At each
place the tool comes down until its tip touches the part, which is the hardest case. "Bricks" is
the way used until now, on the same GPU.

| Design | Tool | Ready, formula | Ready, table and bricks | Toolpaths/s, formula | Toolpaths/s, bricks | Unsure places, of 1,024,000 |
|---|---|---|---|---|---|---|
| `block_with_hole` | from above | 0.6 ms | 23 ms | 20,368 | 14,824 | 0 |
| | from all sides | | | 28,891 | 16,369 | 0 |
| `rounded_pocket` | from above | 0.7 ms | 228 ms | 19,098 | 12,278 | 0 |
| | from all sides | | | 22,023 | 13,151 | 1 |
| `milled_part` | from above | 0.8 ms | 305 ms | 2,762 | 8,608 | 1 |
| | from all sides | | | 4,210 | 7,742 | 812 |

- **Unsure** means: the formula cannot tell whether the tool cuts in there. It says so, and gives the
  least clearance that is certain.
- At 15 places the tool is right at the limit of 0.01 mm, and the two ways count it differently. The
  clearances agree within their stated errors there.
- **Versions of a design:** 1,000 values of one size, each with one toolpath. 24,985 versions a second
  for `block_with_hole` and 1,736 for `milled_part`, changing and compiling on one thread included.
  With the table it is about 3 a second for `milled_part`, from its 305 ms.
- **A fixture stays on the GPU** while the designs beside it are swapped. Tested, not timed yet.

##### Single distances

100,000 points for each of 17 designs, half of them close to the surface: 0 wrong. 90% to 100% of
them are exact, with a stated error of 0.0015 mm at most and of less than 0.001 mm on all designs but
`milled_part`. The others know their side and one end of the distance, or are too close to the
surface to tell. The table still answers those.

##### How it works

- The design becomes a list of simple shapes. The GPU works out all of them at each point, in
  float32 with a bound on every rounding. Processor and GPU give the same bits.
- **Shapes drawn in pieces become one.** A pocket is often drawn as boxes, cylinders and rings that
  overlap, and the faces between them are not there. The formula recognises plates with rounded
  corners, slots, and round or ball-nosed floors. `rounded_pocket` goes from 21 shapes to 2. Without
  this, 8% of the tool places on that part were unsure.
- **A cut that ends outside the part has no end.** That end would only be in the way.
- **Rims and chamfer edges** get one more look, from the place where the missing face would be.

##### The last 1%, 2026-12-08

The formula now gives the exact distance too where the nearest place is an edge between two shapes.
The ten designs of `speedtest/parts`:

| Agreed mark | Before | Now |
|---|---|---|
| At least 99.9% of the distances exact by the formula, 0 wrong | about 99% | 199,987 of 200,000 (99.99%), 0 wrong |
| `milled_part` at least as fast by its formula as by the bricks, GPU only | 3,599 against 9,646 toolpaths a second | 10,141 against 9,554 |
| `18-hole-features`: less than 0.1% of the tool places unsure | 22,503 of 1,024,000 (2.2%) | 0 |

The long test asks 100,000 points of `milled_part`, half of them close to the surface. 98,429 are
exact and none is wrong. My own floor in that test was 98.5%, set on a shorter run. It is now 98.4%
for this part.

Toolpaths a second on the GTX 1080, 1,000 toolpaths of 1,024 places each. "Whole job" includes the
processor's share. On all ten: 0 places unsure and 0 wrong, of 1,024,000.

| Design | GPU, bricks | GPU, formula | Whole job, bricks | Whole job, formula |
|---|---|---|---|---|
| `03-box-through-hole` | 17,836 | 50,767 | 13,546 | 25,146 |
| `10-rect-pattern-holes` | 16,491 | 42,058 | 12,423 | 22,230 |
| `11-circular-pattern-flange` | 17,187 | 33,197 | 12,691 | 19,368 |
| `13-combine-join` | 13,653 | 36,220 | 10,889 | 20,543 |
| `18-hole-features` | 17,373 | 37,630 | 13,199 | 20,635 |
| `40-box-sphere-torus` | 14,412 | 33,582 | 11,675 | 19,925 |
| `block_with_hole` | 20,395 | 44,869 | 14,620 | 25,694 |
| `demo_block` | 17,544 | 40,036 | 13,063 | 20,889 |
| `milled_part` | 9,554 | 10,141 | 8,037 | 8,389 |
| `rounded_pocket` | 15,320 | 38,063 | 11,649 | 21,059 |

How:

- **The edges are worked out from the formula**, as lines and circles, when a design is made ready: 0.1
  to 0.5 ms for simple designs, about 3 ms for `milled_part`, on one thread. The nearest place is then
  the nearest of all faces and edges. Other curves are kept as balls that only say how near they can be.
- **The GPU knows which shapes matter where.** A grid of 16 x 16 x 16 cells per design leaves out the
  shapes that cannot change the answer there. It changes no bit of it.
- **Rare, heavy work runs in a step of its own.** The slowness came from how much each GPU thread had
  to keep, not from the arithmetic.

The price: versions of a design a second. `milled_part` does 1,180, and did 1,486 before, because its
edges are worked out for each version. `block_with_hole` does 13,428 and `demo_block` 7,518.

What is left: 13 of the 20,000 points on `18-hole-features`, most of them where the tip of a drilled
hole meets its wall. The table answers those.

##### What it does not do

This list is from 2026-12-07. The section above replaces its first and last points.


- **It slows down with the number of shapes.** At 18 shapes the bricks are 2 to 3 times as fast, once
  they are made. For many toolpaths on one complex design that does not change, bricks stay better.
- **Other pockets drawn in pieces**, such as an L, keep their seams, and tool places near those can be
  unsure.
- **The stated error grows with the size of the part.** `milled_part` is 100 mm long and has
  the 0.0015 mm above. Larger parts are not measured.
- **No design that holds a STEP solid** (B14).
- **`18-hole-features` is a weak spot.** From above it does 6,925 toolpaths a second by its formula
  and 13,390 by bricks, and 60,082 of 2,048,000 places are unsure. Not understood yet.

`fg` and the engine's interface ask the formula first (`RACE.md`).

##### The same test on an RTX 5070

You ran `speedtest` on another computer on 2026-12-07, twice: RTX 5070, Ryzen 7 9800X3D slowed to
about 1.1 times the i7-8700K. This is the way with bricks, before the formula.

| Job | GTX 1080 | RTX 5070 |
|---|---|---|
| Simulated toolpaths a second | 12,353 | 48,215 and 49,032 |
| 1,000,000 distances | 61.8 ms | 34.5 and 34.0 ms |
| Make the picture | 740 ms | 552 and 552 ms |
| Get a designed part ready | 80 ms | 76 and 75 ms |

0 wrong answers. Getting ready is processor work, so a better GPU does not help it. The formula does.
The time of the simulations includes the processor looking over all tool places and copying them to
the GPU, so the GPU itself may be more than 4 times as fast.

###### Both methods, 2026-12-08

You ran the test again on that computer on 2026-12-08, now with both methods: "old" is bricks, "new"
is the formula. The processor was slowed to 1.07 times the i7-8700K. The result as it came is in
`docs/reports/speedtest/`.

The programs of the test were built on 2026-12-07. Their formula is the one from before "The last 1%"
above, which on the GTX 1080 did 3,599 toolpaths a second on `milled_part` where today's does 10,141.
Today's formula is not measured on the RTX 5070.

| Job | GTX 1080 old | GTX 1080 new | RTX 5070 old | RTX 5070 new |
|---|---|---|---|---|
| Simulated toolpaths a second, GPU only | 15,500 | 14,615 | 72,949 | 68,152 |
| The same, whole job with the processor's part | 12,908 | 12,294 | 53,482 | 50,262 |
| New versions of a design a second, one toolpath each | 8.6 | 4,108 | 9.9 | 8,352 |
| Get a design ready | 85.0 ms | 0.7 ms | 76.0 ms | 0.7 ms |
| Get a design ready and 10,000 distances, all exact | 85.9 ms | 55.2 ms | 76.8 ms | 55.2 ms |
| The same by the formula alone, about 99% exact | | 1.7 ms | | 1.5 ms |
| 1,000,000 distances | 61.7 ms | 71.9 ms | 35.2 ms | 42.2 ms |
| Make the picture | 747 ms | 474 ms | 597 ms | 387 ms |

Simulated toolpaths a second, GPU only, design by design:

| Design | GTX 1080 old | GTX 1080 new | RTX 5070 old | RTX 5070 new |
|---|---|---|---|---|
| `03-box-through-hole` | 17,793 | 41,715 | 78,698 | 145,707 |
| `10-rect-pattern-holes` | 16,709 | 13,985 | 74,089 | 63,196 |
| `11-circular-pattern-flange` | 17,417 | 16,179 | 73,465 | 73,573 |
| `13-combine-join` | 13,709 | 39,241 | 69,412 | 124,253 |
| `18-hole-features` | 17,569 | 10,383 | 82,701 | 48,343 |
| `40-box-sphere-torus` | 14,516 | 29,638 | 70,745 | 110,678 |
| `block_with_hole` | 20,661 | 37,371 | 87,262 | 139,499 |
| `demo_block` | 17,759 | 26,555 | 78,976 | 107,891 |
| `milled_part` | 9,645 | 3,599 | 53,203 | 20,613 |
| `rounded_pocket` | 15,494 | 34,310 | 72,915 | 129,309 |

- **Simulations, GPU only: the RTX 5070 is 4.7 times as fast** with either method (4.71 and 4.66).
  Design by design it is 4.2 to 5.5 times with the old method and 3.2 to 5.7 times with the new one.
  For the whole job it is 4.1 times.
- **Old against new comes out the same on both GPUs:** the new method is 0.94 times as fast on the
  GTX 1080 and 0.93 times on the RTX 5070, over the ten designs.
- **The answers are the same.** 0 wrong on both. The new method could not tell at 22,985 of
  10,240,000 tool places (0.22%), the same number on every design on both GPUs.
- **With the old method the RTX 5070 waited half the time.** In the GPU-only part its driver saw it
  busy 48% of the time with the old method and 93% with the new one. The GTX 1080 was busy 97% with
  both. What it waited for is not measured.
- **Processor work stays as it is.** A design with 10,000 distances, all exact, takes 55.2 ms on
  both computers.

Not measured on the RTX 5070: today's formula, `Engine::simulate`, and parts from STEP files.
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[The formula of a design on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84