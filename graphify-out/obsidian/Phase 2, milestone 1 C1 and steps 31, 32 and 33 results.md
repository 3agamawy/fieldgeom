---
source_file: "docs/reports/PHASE_2_M1.md"
type: "document"
community: "Community 136"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_136
---

# Phase 2, milestone 1: C1 and steps #31, #32 and #33: results

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_2_M1|docs/reports/PHASE_2_M1.md]]
> **Phase 2, milestone 1: C1 and steps #31, #32 and #33: results**
>
> The marks are in [[specsPHASE_2_M1|specs/PHASE_2_M1.md]], numbers 146 to 167. Every number
> below was measured on the development computer (i7-8700K, GTX 1080), through `tools/gentle.ps1`,
> on 2026-12-11. The owner ordered Phase 2 that day in four milestones and has not
> reviewed the marks yet (`DECISIONS.md`, U57): each "pass" below is against a mark the writer set.
>
> Everything in this report is **Implemented & Measured**, and all of it is the **float64 reference
> on the processor**. The GPU was not used: no sweep runs on it before C2. What is still planned
> for a step is under that step in [[ROADMAP|ROADMAP.md]], and what is open is at the end of
> this page.
>
> **The marks at a glance**
>
> | # | Mark | Result |
> |---|---|---|
> | 146 | The cusp height | **pass.** Enclosed in [0.000625097192824, 0.000625098124146] mm above the tip. The closed form, 0.000625097686780 mm, is inside. Half-width 4.657e-10 mm, against a mark of 1e-6 mm (1 nm) |
> | 147 | Where the highest points are | **pass.** In each of the 20 gaps the enclosure holds the closed form, the height is found midway between the two passes within 0.0001 mm, and the point midway at the closed-form height is on the surface within 1e-9 mm |
> | 148 | Provenance | **pass.** At 400 of 400 points under the cut surface the record has the role "swept cut", names the nearest pass and names the cutting stage |
> | 149 | A ball sweeps a capsule | **pass.** 3,954 points outside the tool: the middle of the enclosure is off the capsule by at most 2.913e-13 mm, and the widest enclosure is 7.319e-13 mm |
> | 150 | The sweep against places along the move | **pass.** 1,469 points outside the tool, for ball, flat and bull ends on level, upright and slanted moves: off the reference by at most 1.386e-13 mm, widest enclosure 3.553e-13 mm |
> | 151 | The same bits from both compilers | **pass.** The two ends of the cusp enclosure are `40330028f7640000` and `40330028f7680000` from MSVC and from clang-cl, after 3,532 boxes with both. They are pinned in the test |
> | 152 | Ranges enclose | **pass.** 6,000 points in 300 boxes lie in the range of their box. The distance to a stage holds an independent outline distance at 20,000 points, widest enclosure 2.842e-14 mm |
> | 153 | In the material | **pass.** 1,500 points, all certified and "exact": off the reference by at most 4.263e-14 mm, widest stated bound 5.329e-14 mm |
> | 154 | In the air: the lower bound holds | **pass.** 600 points in what was cut away, 25,104 tries: 0 points of the stock nearer than an answer allows |
> | 155 | A cusp is not called exact | **pass.** Above the ridge: bound-only, "at least 0.009371958 mm", where the ridge is 0.009374902 mm away. Above the groove: certified, 0.005000001 mm give or take 5.0e-10 mm |
> | 156 | Leaving moves out changes no bit | **pass.** 1,000 points and 1,000 boxes on a cube with 60 moves: 0 differ. 3.6 of the 60 moves were asked for each point |
> | 157 | No certified answer without a witness | **pass.** Of the 600 points of mark 154, 452 are certified and each has its witness. The other 148 are bound-only and have none |
> | 158 | Every move is a state | **pass.** 8 states of a stock of 7 moves, 300 points each: every answer has the bits of a stock built with only those moves and names its state. State 8 is refused with the code `stock.state` |
> | 159 | Far and tilted setups | **pass.** 1,500 points at 1,000, 10,000, 100,000 and 1,000,000 mm from machine zero: every answer within the stated bounds of the setup at machine zero, 0 unknown, 0 statuses changed |
> | 160 | How the bound grows | **pass.** Widest bound 6.123e-10 mm at machine zero and 7.679e-9 mm at 1,000,000 mm, which is 66.0 steps of a float64 there. The mark allows 1e-8 mm plus 64 steps |
> | 161 | Mixing is refused by name | **pass.** The code is `frames.mixed`, and the message names "work" and "machine". A point already in the field's frame has exactly 0 added |
> | 162 | The check can fail | **pass.** With the far points rounded to float32 at about 2,600 mm, 563 of 563 certified answers leave their bounds, by up to 1.221e-4 mm |
> | 163 | Several placements | **pass.** Two placements of one stock, 800 points: answers 4.524e-12 mm apart at most, each pair within its bounds |
> | 164 | Tiles give the bits of the whole run | **pass.** 600 points of a stock with a sweep of 2,000 moves, room for 50 points: 12 tiles, 0 answers differ |
> | 165 | Out of time, or cancelled | **pass.** Stopped after 300 of 600 points with the fast evaluator and after 250 with the reference alone: every point has the bits of the whole run or is unknown with its reason |
> | 166 | A planted fault | **pass.** A fault thrown at tiles 0, 5 and 10, and a silent fault of 1 mm at the same tiles: each is reported, 0 wrong answers leave, and the fast evaluator is not asked again. With the recheck off, the 50 wrong answers of one tile get through, which is why it is there |
> | 167 | Time and memory are reported | **pass.** The result gives the bytes needed (42,496), the most taken at once (7,296 of 7,296 allowed), the tiles and the seconds |
>
> **The tool**
>
> `include/fieldgeom/sweep/profile.h`, `src/sweep/profile.cpp`. A tool is a stack of round stages
> in `(r, z)`. A stage has a radius, a corner radius, a bottom and a top, each an interval, and the
> zone of the tool it is. `ball_end`, `flat_end` and `bull_nose` make nominal tools, and
> `with_stage` puts a shank or a holder on top. A profile that cannot be used is refused in words:
> no stage, a corner larger than the radius, a top below the corner, a number that is not finite.
>
> The distance to a stage is one closed form in `(r, z)`, monotone in its two arguments, so the
> same formula gives the enclosure for a box of points and for a tool whose numbers are ranges. A
> test asks a tool whose radius is a range and checks that the answer holds the answers of the
> smallest and the largest tool the range allows.
>
> **C1. The cusp**
>
> `include/fieldgeom/sweep/sweep.h`, `src/sweep/sweep.cpp`, `query::highest_point` in
> `src/query/query.cpp`, a `Sweep` leaf in the graph and the compiler.
>
> **The case** is that of [[specsC1|specs/C1.md]]: a cube of 20 mm, a ball end of radius 2 mm,
> 41 passes along `+x` from `x = -4` to `x = 24` at `y = 8.0, 8.1, ..., 12.0`, the tip at `z = 19`.
> The window is `x` in [5, 15], `y` in [9, 11]. The expected height of the ridge above the tip is
>
> *… 209 more lines in the source.*

Open in VS Code: [docs/reports/PHASE_2_M1.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_2_M1.md:1)
<!-- context:end -->

## Connections
- [[31. The stock]] - `contains` [EXTRACTED]
- [[32. Frames]] - `contains` [EXTRACTED]
- [[33. Limits of memory and time]] - `contains` [EXTRACTED]
- [[After the stop (2026-12-11)]] - `contains` [EXTRACTED]
- [[Both compilers, the format check and Linux]] - `contains` [EXTRACTED]
- [[C1. The cusp]] - `contains` [EXTRACTED]
- [[Every file changed or added in this milestone]] - `contains` [EXTRACTED]
- [[Faults found on the way]] - `contains` [EXTRACTED]
- [[The marks at a glance]] - `contains` [EXTRACTED]
- [[The tool]] - `contains` [EXTRACTED]
- [[What is not built]] - `contains` [EXTRACTED]
- [[What waits for the owner]] - `contains` [EXTRACTED]
- [[reportsPHASE_2_M1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_136