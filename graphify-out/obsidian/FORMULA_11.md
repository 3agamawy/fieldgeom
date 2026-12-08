---
source_file: "docs/reports/FORMULA.md"
type: "document"
community: "Community 269"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_269
---

# FORMULA.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/FORMULA.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FORMULA.md) · 131 lines

Recent commits:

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
<!-- context:end -->

## Connections
- [[The formula of a design on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_269