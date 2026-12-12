---
source_file: "docs/reports/PHASE_2_M1.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# reports/PHASE_2_M1.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/PHASE_2_M1.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_2_M1.md) · 269 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers

### Full text

#### Phase 2, milestone 1: C1 and steps #31, #32 and #33: results

The marks are in [[specsPHASE_2_M1|specs/PHASE_2_M1.md]], numbers 146 to 167. Every number
below was measured on the development computer (i7-8700K, GTX 1080), through `tools/gentle.ps1`,
on 2026-12-11. The owner ordered Phase 2 that day in four milestones and has not
reviewed the marks yet (`DECISIONS.md`, U57): each "pass" below is against a mark the writer set.

Everything in this report is **Implemented & Measured**, and all of it is the **float64 reference
on the processor**. The GPU was not used: no sweep runs on it before C2. What is still planned
for a step is under that step in [[ROADMAP|ROADMAP.md]], and what is open is at the end of
this page.

##### The marks at a glance

| # | Mark | Result |
|---|---|---|
| 146 | The cusp height | **pass.** Enclosed in [0.000625097192824, 0.000625098124146] mm above the tip. The closed form, 0.000625097686780 mm, is inside. Half-width 4.657e-10 mm, against a mark of 1e-6 mm (1 nm) |
| 147 | Where the highest points are | **pass.** In each of the 20 gaps the enclosure holds the closed form, the height is found midway between the two passes within 0.0001 mm, and the point midway at the closed-form height is on the surface within 1e-9 mm |
| 148 | Provenance | **pass.** At 400 of 400 points under the cut surface the record has the role "swept cut", names the nearest pass and names the cutting stage |
| 149 | A ball sweeps a capsule | **pass.** 3,954 points outside the tool: the middle of the enclosure is off the capsule by at most 2.913e-13 mm, and the widest enclosure is 7.319e-13 mm |
| 150 | The sweep against places along the move | **pass.** 1,469 points outside the tool, for ball, flat and bull ends on level, upright and slanted moves: off the reference by at most 1.386e-13 mm, widest enclosure 3.553e-13 mm |
| 151 | The same bits from both compilers | **pass.** The two ends of the cusp enclosure are `40330028f7640000` and `40330028f7680000` from MSVC and from clang-cl, after 3,532 boxes with both. They are pinned in the test |
| 152 | Ranges enclose | **pass.** 6,000 points in 300 boxes lie in the range of their box. The distance to a stage holds an independent outline distance at 20,000 points, widest enclosure 2.842e-14 mm |
| 153 | In the material | **pass.** 1,500 points, all certified and "exact": off the reference by at most 4.263e-14 mm, widest stated bound 5.329e-14 mm |
| 154 | In the air: the lower bound holds | **pass.** 600 points in what was cut away, 25,104 tries: 0 points of the stock nearer than an answer allows |
| 155 | A cusp is not called exact | **pass.** Above the ridge: bound-only, "at least 0.009371958 mm", where the ridge is 0.009374902 mm away. Above the groove: certified, 0.005000001 mm give or take 5.0e-10 mm |
| 156 | Leaving moves out changes no bit | **pass.** 1,000 points and 1,000 boxes on a cube with 60 moves: 0 differ. 3.6 of the 60 moves were asked for each point |
| 157 | No certified answer without a witness | **pass.** Of the 600 points of mark 154, 452 are certified and each has its witness. The other 148 are bound-only and have none |
| 158 | Every move is a state | **pass.** 8 states of a stock of 7 moves, 300 points each: every answer has the bits of a stock built with only those moves and names its state. State 8 is refused with the code `stock.state` |
| 159 | Far and tilted setups | **pass.** 1,500 points at 1,000, 10,000, 100,000 and 1,000,000 mm from machine zero: every answer within the stated bounds of the setup at machine zero, 0 unknown, 0 statuses changed |
| 160 | How the bound grows | **pass.** Widest bound 6.123e-10 mm at machine zero and 7.679e-9 mm at 1,000,000 mm, which is 66.0 steps of a float64 there. The mark allows 1e-8 mm plus 64 steps |
| 161 | Mixing is refused by name | **pass.** The code is `frames.mixed`, and the message names "work" and "machine". A point already in the field's frame has exactly 0 added |
| 162 | The check can fail | **pass.** With the far points rounded to float32 at about 2,600 mm, 563 of 563 certified answers leave their bounds, by up to 1.221e-4 mm |
| 163 | Several placements | **pass.** Two placements of one stock, 800 points: answers 4.524e-12 mm apart at most, each pair within its bounds |
| 164 | Tiles give the bits of the whole run | **pass.** 600 points of a stock with a sweep of 2,000 moves, room for 50 points: 12 tiles, 0 answers differ |
| 165 | Out of time, or cancelled | **pass.** Stopped after 300 of 600 points with the fast evaluator and after 250 with the reference alone: every point has the bits of the whole run or is unknown with its reason |
| 166 | A planted fault | **pass.** A fault thrown at tiles 0, 5 and 10, and a silent fault of 1 mm at the same tiles: each is reported, 0 wrong answers leave, and the fast evaluator is not asked again. With the recheck off, the 50 wrong answers of one tile get through, which is why it is there |
| 167 | Time and memory are reported | **pass.** The result gives the bytes needed (42,496), the most taken at once (7,296 of 7,296 allowed), the tiles and the seconds |

##### The tool

`include/fieldgeom/sweep/profile.h`, `src/sweep/profile.cpp`. A tool is a stack of round stages
in `(r, z)`. A stage has a radius, a corner radius, a bottom and a top, each an interval, and the
zone of the tool it is. `ball_end`, `flat_end` and `bull_nose` make nominal tools, and
`with_stage` puts a shank or a holder on top. A profile that cannot be used is refused in words:
no stage, a corner larger than the radius, a top below the corner, a number that is not finite.

The distance to a stage is one closed form in `(r, z)`, monotone in its two arguments, so the
same formula gives the enclosure for a box of points and for a tool whose numbers are ranges. A
test asks a tool whose radius is a range and checks that the answer holds the answers of the
smallest and the largest tool the range allows.

##### C1. The cusp

`include/fieldgeom/sweep/sweep.h`, `src/sweep/sweep.cpp`, `query::highest_point` in
`src/query/query.cpp`, a `Sweep` leaf in the graph and the compiler.

**The case** is that of [[specsC1|specs/C1.md]]: a cube of 20 mm, a ball end of radius 2 mm,
41 passes along `+x` from `x = -4` to `x = 24` at `y = 8.0, 8.1, ..., 12.0`, the tip at `z = 19`.
The window is `x` in [5, 15], `y` in [9, 11]. The expected height of the ridge above the tip is
`R - sqrt(R^2 - (s/2)^2)` = 0.000625097686779504 mm.

**How it is measured.** A search over boxes, judged by the range of the stock's field, with a
tolerance of 1e-9 mm. A box that is certainly air is dropped. A box that is certainly material,
or a point on a box's floor that is certainly inside, raises the floor. The search visited 3,532
boxes and halved 0 times along `x`, 969 times along `y` and 1,173 times along `z`. It ended
complete: no box was left that could hold a higher point.

**The benchmark** `c1.cusp` of `fg_bench` runs the same search, five times:

| Compiler | Time, the middle of five | The least of five | Boxes | Middle of the enclosure off the closed form | Half-width |
|---|---|---|---|---|---|
| MSVC 19.37 | 1.07 s | 1.05 s | 3,532 | 2.8e-11 mm | 4.7e-10 mm |
| Clang 16.0.5 (clang-cl) | 0.99 s | 0.95 s | 3,532 | 2.8e-11 mm | 4.7e-10 mm |

One thread, on the processor. The time is the search: making the stock takes none that shows.

##### #31. The stock

`include/fieldgeom/process/stock.h`, `src/process/stock.cpp`.

**The scene of marks 153, 154, 157 and 158:** a cube of 40 mm, cut first by a bull nose of radius
4 mm with a corner of 1 mm along four moves (a level pass, a slanted one, a level one back, and a
plunge), then by a ball end of radius 3 mm along three moves (a level pass across the first cut
and two slanted ones). The reference is an outline distance of the tool taken piece by piece,
minimised over places along each move, with none of the engine's formulas (`tests/cut_support.h`).

**What an answer claims, as measured.** In the material every one of 1,500 answers is certified
and exact. In the air, of 600 answers 452 are certified with a witness and 148 are bound-only.
The 148 are the places where the nearest material is a ridge or the line where two cuts meet: the
least distance to the tool at one place is then smaller than the distance to the material, and
the engine says "at least". Step #19 (Phase 3) is the one that gives the exact distance there.

**The cusp of mark 155.** A point 0.01 mm above the tip height, over the ridge between two
passes. The ridge is 0.009374902 mm below it. The engine answers "at least 0.009371958 mm",
bound-only. Asked "is it above 0.009 mm" it says yes. Asked "is it above 0.0095 mm" it says
"cannot say", and asked "is it below 0.5 mm" it says "cannot say": a lower bound proves neither.

##### #32. Frames

`include/fieldgeom/process/frames.h`, `src/process/frames.cpp`.

**The setup of marks 159 to 163:** a fixture placed in the machine, the stock placed on the
fixture, and a work frame placed in the stock and tilted about `x`, in which three moves of a
ball end of radius 3 mm are programmed. The cube is 40 mm. For the far setups the fixture is
moved to `(D, -0.75 D, 0.4 D)` and turned 30 degrees about `z`.

| Distance `D` from machine zero | Answers apart, at most | Widest stated bound | In steps of a float64 at `D` | Statuses changed |
|---|---|---|---|---|
| 0 (the setup compared with) | | 6.123e-10 mm | | |
| 1,000 mm | 4.428e-12 mm | 6.195e-10 mm | 5,449.6 | 0 |
| 10,000 mm | 3.956e-11 mm | 6.766e-10 mm | 371.9 | 0 |
| 100,000 mm | 3.732e-10 mm | 1.279e-9 mm | 87.9 | 0 |
| 1,000,000 mm | 4.138e-9 mm | 7.679e-9 mm | 66.0 | 0 |

1,500 points each. The bound at machine zero is not zero, because an answer near the surface
carries the width of its witness. A point moved there and back through four frames lands in a
box of radius 1.796e-11 mm at most (2,000 points).

##### #33. Limits of memory and time

`include/fieldgeom/eval/budget.h`, `src/eval/budget.cpp`.

**The workload of marks 164 to 167:** a cube of 100 mm with one cut of 2,000 passes of a ball
end of radius 3 mm, 0.05 mm apart, and 600 points in the top 10 mm of the cube and just above
it. The fast evaluator is a stand-in:
the reference itself behind a wrapper that counts its calls and can be told to throw at a chosen
call or to answer 1 mm wrong at a chosen call. Its stated cost is 4,096 bytes and 64 bytes for
every point.

- **Tiles.** With 7,296 bytes allowed there is room for 50 points: 12 tiles, and the 600 answers
  have the bits of the whole run. The run took 2.1 s. With 1,000 bytes allowed there is no room
  for one point: the reference answers all 600 and the result says "not enough memory".
- **Time.** With a clock that advances one second at every look and 6.5 seconds allowed, the job
  stops after 300 points with the fast evaluator and after 250 points with the reference alone.
  The other points are unknown, with the reason "out of time". A cancelled job ends the same
  way, with the reason "cancelled".
- **Faults.** See mark 166.

**What this is not yet.** The layer is not under the GPU, because no sweep runs there before C2,
and it is not in the jobs of the service. Every number of this section is from the stand-in.

##### Faults found on the way

Each was found by a test of this milestone before anything was reported, and each is mended.

- **A wild lower end on slanted moves.** The sampling came back to places one rounding apart,
  and a chord through two such samples has any slope. A sample within 2% of the bracket of an
  earlier one is now reused (`DECISIONS.md`, G87).
- **Level moves were not seen as level.** The difference of two equal heights, taken as
  intervals, is not exactly zero, so every level move took the sampled path and the cusp test did
  not end in ten minutes. The difference is now taken exactly (G88). The test takes 1.1 s.
- **The height search had no floor.** A box that holds the surface is never all material, so
  nothing raised the floor, and the search split boxes down to 1e-15 mm. A point on a box's floor
  that is certainly inside now raises it (G94).
- **A tool with more than 4,096 stages would have wrapped its face number.** The compiler
  allowed 262,144. It refuses more than 4,096 now. No test tool has more than two stages.

##### Both compilers, the format check and Linux

All on 2026-12-11, on the development computer, through `tools/gentle.ps1`, one run at a time,
on the source tree as it stands at the end of the milestone.

| Run | Result |
|---|---|
| `tools/build.ps1 -Format` (MSVC 19.37) | **626 of 626 tests pass**, in 1,631 s. No warning. The format check passes on 268 files |
| `tools/build.ps1 -Preset clang-cl -Format` (Clang 16.0.5) | **626 of 626 tests pass**, in 1,487 s. No warning. The format check passes on 268 files |
| The two compilers side by side | every line the 22 new tests print is the same from both, digit for digit, but for the seconds of one run (2.19 s and 2.00 s) |
| The layering check | passes, as part of both suites: `sweep` holds no process term and includes only `core` |
| The page | not touched in this milestone. Its tests were not run again |
| Linux, on GitHub | **not run for this milestone**, because nothing of it is pushed. The run for Phase 1.5 (commit 7df99710b) ended in success |

The suite grew from 604 tests to 626: the 22 of this milestone. Three of them take more than 5 s
and stand in `tests/slow_tests.txt`: of the MSVC run, the 73 slow tests took 1,406 s and the
other 553 took 223 s. Before the two runs, 13 of the new and changed files were formatted:
spacing only. The documents were edited after the runs began; no test reads a document.

##### What waits for the owner

- **The review of marks 146 to 167** ([[specsPHASE_2_M1|specs/PHASE_2_M1.md]]). Each "pass"
  above is against a mark the writer set.
- **Items 1 to 3 of the order for Phase 2.** The message arrived from its item 4 on
  (`DECISIONS.md`, U57).
- **The readings of that order:** the sequence of the steps, #17 after #14, a stop after each
  milestone, and marks written by the writer and reviewed at the stop.
- **The width of the record** (the reminder asked for with U46). The record of a swept cut fits
  the 64 bits: 1,048,576 moves of one cut, 4,096 stages of one tool, 262,144 cuts. Whether 64
  bits stay is the owner's to say.
- **Before C2:** the draft marks of [[C2|specs/C2.md]], the surface of the workload,
  how many points are checked with every move asked, and which GPU the times are reported for.
- **Before the four steps for design with AI** (U58): where requirements are written, which
  kinds come first, and which system is the baseline for the first-draft measurement.
- **Before C3:** what the toolpath format keeps (B10), the first dialect of G-code, and the
  tolerance for a gouge ([[C3|specs/C3.md]]).
- **#32:** the travel and the rotary axes of the machine. **#33:** how much memory and how long
  a job may take.
- **From before:** the two open items of P6 and the drawing of flat faces (A11), and the review
  of marks 94 to 145. C8 is answered, yes to both (U39). C9 was dropped by the owner (U45).
- **The word to commit and push.** Linux runs only after a push.

##### After the stop (2026-12-11)

The owner answered the same day (`DECISIONS.md`, U59). Marks 146 to 167 are accepted as written.
The order of Phase 2 is confirmed. The record stays at 64 bits. The milestone is committed and
pushed. The draft marks of C2 are accepted too, with its four proposals, and are marks 168 to
175. B10 is answered, the first G-code is that of the Mazatrol 640M control, and no number for a
gouge is fixed in the engine. Still open of the list above: items 1 to 3 of the order, which
were not seen; the travel and the rotary ranges of the machine; the limits of memory and time
for each kind of job; which kinds of requirement come first; and the items from before.

##### What is not built

Said here so that nothing above is read as more than it is.

- **No sweep runs on the GPU.** Everything above is float64 on the processor. The mark of 50 nm
  for the float32 path is set with C2.
- **The layer for limits is not under the GPU and not in the service.** Its tests use a stand-in.
- **Only straight moves.** No arcs, no G-code, no playback, no deviation map, no flags: C3.
- **Leaving moves out looks at the box of every move.** It changes no bit, and it does not scale
  to 500,000 moves: the index is C2.
- **In the air, where two cuts meet or a ridge is nearest, the answer is a lower bound.** Exact
  distances there are step #19, in Phase 3.
- **No closest point is given for a point in the material.**
- **Stages are cylinders with a rounded lower corner.** Tapers and barrels come with #15. The
  centre of a flat end that does not cut is not a zone of its own yet.
- **A `Sweep` cannot be saved in a shape file.** The file format is frozen at version 1, and what
  a cut looks like in a file belongs to the toolpath format (B10).
- **Two cuts that are the same tool along the same moves are one sweep**, and a record of their
  surface names the first of them.
- **Nothing of this milestone had run on Linux when this report was written**: it was not
  pushed yet. The page was not
  touched, so its tests were not run again.

##### Every file changed or added in this milestone

Added, the engine:

- `include/fieldgeom/sweep/profile.h`, `src/sweep/profile.cpp`: the tool as round stages.
- `include/fieldgeom/sweep/sweep.h`, `src/sweep/sweep.cpp`: straight moves, the method for them,
  and the swept solid as a field.
- `include/fieldgeom/process/stock.h`, `src/process/stock.cpp`: the stock and its states (#31).
- `include/fieldgeom/process/frames.h`, `src/process/frames.cpp`: the frames of a setup (#32).
- `include/fieldgeom/eval/budget.h`, `src/eval/budget.cpp`: limits of memory and time (#33).

Added, the tests: `tests/cut_support.h`, `tests/sweep_test.cpp` (8 tests),
`tests/stock_test.cpp` (6), `tests/frames_test.cpp` (5), `tests/budget_test.cpp` (3).

Added, the documents: `docs/specs/PHASE_2_M1.md`, `docs/specs/C2.md`, `docs/specs/C3.md`, and
this report.

Changed, the engine:

- `include/fieldgeom/graph/graph.h`, `src/graph/graph.cpp`: a `Sweep` node is accepted in a
  graph (`add_sweep`), with its distance class.
- `include/fieldgeom/compile/program.h`, `src/compile/compile.cpp`: a `Sweep` leaf, its record,
  its evaluation and its range, and the limits of the record for it.
- `include/fieldgeom/query/query.h`, `src/query/query.cpp`: `highest_point`.
- `bench/main.cpp`: the benchmark `c1.cusp`.
- `CMakeLists.txt`, `tests/CMakeLists.txt`: the new files.
- `tools/check_layering.cmake`: the module `sweep` among the geometry modules.
- `tests/slow_tests.txt`: three of the new tests take more than 5 s.

Changed, the documents: `README.md`, `CLAUDE.md`, `docs/ROADMAP.md`, `docs/TASKS.md`,
`docs/DECISIONS.md` (U57, G85 to G94), `docs/OPEN_QUESTIONS.md`, `docs/ARCHITECTURE.md`
(sections 2, 7.4 and 8), `docs/REFERENCES.md`, `docs/specs/C1.md`, and one line of
`docs/reports/PHASE_1_5.md` (the Linux run for Phase 1.5 ended in success).

Nothing is committed or pushed.
<!-- context:end -->

## Connections
- [[C2]] - `references` [EXTRACTED]
- [[C3]] - `references` [EXTRACTED]
- [[Phase 2, milestone 1 C1 and steps 31, 32 and 33 results]] - `contains` [EXTRACTED]
- [[REFERENCES_1]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]
- [[specsPHASE_2_M1]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84