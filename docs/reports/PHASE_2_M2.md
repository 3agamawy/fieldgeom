# Phase 2, milestone 2: C2, culling for tool sweeps: results

The marks are in [specs/C2.md](../specs/C2.md), numbers 168 to 175. The owner accepted them as
written on 2026-12-11 (`DECISIONS.md`, U59). Every number below was measured on the development
computer (i7-8700K, GTX 1080), through `tools/gentle.ps1`, on 2026-12-11. Every time on the GPU
is a time on the GTX 1080. The RTX 5070 was not run.

Everything in this report is **Implemented & Measured**. What is still planned for C2 is under
it in [ROADMAP.md](../ROADMAP.md), and what is not built is at the end of this page.

## The marks at a glance

| # | Mark | Result |
|---|---|---|
| 168 | The same bits with and without culling | **pass.** 40 random scenes, 6,000 points and 6,000 boxes, each asked of the swept solid and of the stock that was cut: value, bound, gradient, record and status differ in 0. The index asked 3.5% of the entries |
| 169 | No false cull | **pass.** 10,000 seeded points of the large workload. The index left out 9,999,147,344 entries, and each was asked by itself: nearer than the answer 0, would be named in its place 0, a lower end below the answer's 0 |
| 170 | No missed contact | **pass.** 240 placements of a ball against the stock, from 6 directions. 152 stay clear, by at least 2.399e-02 mm, each proven by its bound. 88 touch or cannot be proven clear. With and without the index: 0 differ. Points of a clear ball found in the material: 0 |
| 171 | The workload | **pass.** 500,000 cutter locations over a shallow dome. The index is built in 0.737 s. One point takes 93.3 µs on the float64 reference and asks 83.3 of the 999,998 entries. The most memory taken was 539.1 MB, against the 16 GB of the mark |
| 172 | The GPU against the reference | **pass.** 10,000 points of the large workload and 4,000 of a small one: answers outside their stated bound 0. Certified on the GPU and not by the reference: 0. Widest stated bound 1.717e-05 mm. 1,000,000 points take 4.530 s on the GTX 1080 |
| 173 | The cusp on the GPU | **pass.** Enclosed in [0.000623703, 0.000625610] mm above the tip. The closed form, 0.000625098 mm, is inside. Half-width 9.537e-07 mm (0.95 nm), against a mark of 50 nm |
| 174 | Limits | **pass.** The stock of the large workload under a forced limit of 76,520,684 bytes: 16 tiles of 625 points, 0 answers differ from the run without tiles. 6 planted faults: 6 reported, wrong answers that left 0 |
| 175 | Both compilers | **pass.** The tree of the small workload with 2,000 answers and ranges gives the bits `a52ab20f0b03bbca` from MSVC and from clang-cl. They are pinned in the test. All 639 tests pass with both |

## What was built

- **An index of the moves** (`sweep/move_index.h`): a tree of boxes over entries. An entry is
  one stage of the tool on one move. The box of an entry is rounded: the box of the core of the
  stage along the move, with the corner radius around it. For a ball end that is as round as the
  ball.
- **A walk that changes no bit** (`Swept::plain`): nearer branch first, and a branch or an entry
  is left out only when its rounded box is certainly farther than the best answer so far.
- **A tighter method for moves that are not level**: planes behind the stage in place of chords.
- **A float32 path** (`sweep/kernel32.h`): one kernel that the processor and the GPU both
  compile, with outward rounding, so every answer is a range that holds the true distance.
- **The GPU engine of a cut** (`gpu::SweepEngine`), and the limits of memory and time of step #33
  around it (`process::make_float32_evaluator`).
- **The benchmark program** `fg_c2_raster`, which makes the workload and runs every check of
  this page on it.

The decisions and their reasons are G95 to G106 of [DECISIONS.md](../DECISIONS.md).

## The index and the rule for leaving out (marks 168 and 171)

The rule was built three times. Each time the answers were the same bits. What changed is how
much is asked.

| The box of an entry | Entries asked for a point, small workload | Large workload, for a point |
|---|---|---|
| A plain box around the stage | 1,169.3 | not run |
| A rounded box that says nothing for a point in it | 524.3 | 957.6 µs, 1,634.9 entries asked (85.8 near the surface, 7,831.2 anywhere, most 37,624) |
| A rounded box that bounds how deep a point in it can be (as built) | 47.9 | 93.3 µs, 83.3 entries asked (55.3 near the surface, 195.0 anywhere, most 5,575) |

The small workload has 19,999 moves and 39,998 entries, and 300 points. The large workload is
below. "Near the surface" is the four points of five that lie within 2 mm of the surface that
was cut. "Anywhere" is the fifth, anywhere around the block.

The last row is what made the difference. A point in the sweep of the holder is inside the box
of every move near it, and a box that says nothing there lets every such move be asked. A stage
is convex and lies in its rounded box, so a point is no deeper in the stage than it is in the
box. With that bound a point asks only the moves whose axis is about as near as the nearest one.

The tree of a small case: 110 entries in 31 nodes, 16 leaves, 5 deep, 9,272 bytes.

## The workload (mark 171)

A block of 100 by 100 by 30 mm. A dome of 400 mm radius, 29 mm high at its middle. A ball end of
3 mm radius with 20 mm of flute, in a holder of 12 mm radius. 500 passes of 1,000 cutter
locations: 500,000 cutter locations, 499,999 moves, 2 stages, 999,998 entries.

| What | Measured |
|---|---|
| The index, built with the swept solid | 0.737 s. 262,143 nodes, 131,072 leaves, 18 deep, 79.0 MB |
| The swept solid, float64 reference, 10,000 points | 93.3 µs a point. 83.3 entries asked for a point, which is 0.0083% of them. 325.2 boxes looked at. 1.120 µs for an entry asked |
| The stock, cut and compiled | 0.727 s |
| The stock, float64 reference, 10,000 points | 310.7 µs a point. 7,395 of 10,000 points certified, widest bound of them 5.000e-10 mm |
| The same, in the second run | index 0.803 s, swept solid 97.4 µs a point, stock cut in 0.786 s and 323.1 µs a point |
| The float32 lists | made in 0.277 s, 72.9 MB |
| The most memory taken | 486.9 MB in the run with the check of mark 169. 539.1 MB in the run with 1,000,000 points on the GPU |

The workload was run twice at full size. The first run, with the check of mark 169, gave the
float64 numbers of the table. The second, after the last change to the float32 kernel and
without that check, gave the float32 and GPU numbers of this page. It took 30 s.

The stock costs more for a point than the swept solid because a certified answer inside the
material needs a witness: a point of the surface, found by a search.

## No false cull (mark 169)

The check does not go through the rule it checks (G100). For every point, each entry the index
left out is asked by itself, with no index, no box and no order. Three things are counted: is it
nearer than the answer, would it be named in its place, is its lower end below the answer's.

| Workload | Entries left out, each asked by itself | Nearer | Named in its place | Lower end below |
|---|---|---|---|---|
| Small: 19,999 moves, 300 points | 11,985,018 | 0 | 0 | 0 |
| Large: 499,999 moves, 10,000 points | 9,999,147,344 | 0 | 0 | 0 |

Every entry of every point is accounted for: it was asked by the walk or by the check. The
check of the large workload took 1,602 s on 6 threads, 0.961 µs for an entry.

The same check at full size was also run on the second version of the rule, before the third
was written: 9,983,631,449 entries left out, 0, 0 and 0, in 1,615 s on 6 threads.

## No missed contact (mark 170)

A ball is placed against the stock 240 times, from 6 directions. The answer is "touches" or
"stays clear by at least this much". 152 stay clear, by at least 2.399e-02 mm, and each is proven
by its bound. 88 touch or cannot be proven clear. With the index and with every entry asked, 0
answers differ. Points of a ball that was called clear, found in the material: 0.

## Planes in place of chords

A move that is not level was bounded by chords through samples in milestone 1. A stage is
convex, so it lies behind a plane through its farthest point in a direction, and the distance to
that plane bounds the distance to the stage from below.

| Method | Widest enclosure, 20,000 moves that are not level |
|---|---|
| Planes (as built) | 1.634e-13 mm outside the tool, 5.962e-14 mm inside |
| Chords (kept as `chord_move_sweep`) | 3.291e-09 mm |

The two enclosures were apart for 0 of the 20,000 moves. The farthest point of a stage in a
direction: 400 stages and directions, points of the stage beyond it 0, and the stated farthest
point is beyond the true one by at most 1.385e-07 mm.

The cusp of C1 on the float64 reference is unchanged by all of this: the same two ends,
`40330028f7640000` and `40330028f7680000`, after the same 3,532 boxes.

## The float32 path on the processor

The kernel is one header, and the processor compiles it too. So the method is tested where
there is no GPU. Its ranges are one step wider than those of the GPU.

| Run | Ranges that do not hold the reference | Largest difference from the reference | Widest stated bound | Within 5 mm of the tool |
|---|---|---|---|---|
| 30 random scenes: 3,600 points and 1,200 boxes, swept solid and stock | 0 | not printed | 1.230e-04 mm | 8.559e-05 mm |
| Large workload: 10,000 points, swept solid | 0 | 1.134e-05 mm | 3.815e-05 mm | 2.098e-05 mm |

In the random scenes the walk and every entry asked gave the same bits: 0 differ. On the large
workload 4,927 points are certainly outside the swept solid, and the reference says the same of
each of them. 158 answers name another move or stage than the reference: where two entries are
nearer to each other than float32 can tell apart, either may be named.

The 10,000 points took 0.210 s on 6 threads. The float32 lists of the large workload were made
in 0.277 s and take 72.9 MB.

**What float32 costs, said plainly.** The reference states 5.000e-10 mm on this workload. The
float32 path states up to 3.815e-05 mm on the processor and 1.717e-05 mm on the GPU, and up to
1.230e-04 mm in random scenes with long moves and tall holders. These are stated bounds, and
every one of them held. They are not errors: the largest difference that was found is in the
table. But an answer nearer to zero than its bound is not decided by float32, and goes to the
reference.

## The GPU against the reference (mark 172)

Every answer of the GPU is a range. It is "within its stated bound" when the range holds the
answer of the reference.

| Run | Points | Outside its stated bound | Largest difference from the reference | Widest stated bound | Certified on the GPU | Of them not certified by the reference |
|---|---|---|---|---|---|---|
| Small workload (19,999 moves), swept solid | 4,000 | 0 | 7.322e-06 mm | 1.574e-05 mm | 1,952 | 0 |
| Small workload, stock | 4,000 | 0 | not printed | 2.384e-06 mm, of the certified | 1,335 | 0 |
| Large workload (499,999 moves), swept solid | 10,000 | 0 | 9.101e-06 mm | 1.717e-05 mm | 4,927 | 0 |

Within 5 mm of the tool the widest stated bound is 1.478e-05 mm on the small workload and
9.298e-06 mm on the large one. On the stock of the small workload the reference certifies 2,634
points and the GPU 1,335: the GPU looks for no witness, so it says less, and never more (G102).
Another move or stage than the reference is named at 142 points of the small workload and 144
of the large one.

| Time on the GTX 1080, large workload | Measured |
|---|---|
| The lists copied to the GPU | 0.108 s, 72.9 MB on it |
| 10,000 points | 0.103 s, 10.3 µs a point |
| 1,000,000 points, the best of 3 runs | 4.530 s on the GPU, 4.540 s with both copies. 4.53 µs a point, 220,739 points a second |
| The float64 reference, one thread, the same run | 97.4 µs a point |
| The float32 kernel on the processor, 6 threads | 21.0 µs a point |

The points of the large run are drawn like the sample: four of five within 2 mm of the surface
that was cut. They are timed and not compared. The 10,000 points above are compared.

## The cusp from the float32 path (mark 173)

The cusp of C1: a ball end of 2 mm radius, passes 0.1 mm apart. The closed form of the height
is 0.000625097686780 mm above the tip. The search is the one of C1 (`query::highest_point`),
asked through the float32 kernel.

| Where | Width asked | The height, mm above the tip | Half-width | Boxes | Time |
|---|---|---|---|---|---|
| float64 reference (C1) | 1 nm | [0.000625097192824, 0.000625098124146] | 4.657e-10 mm | 3,532 | not timed |
| float32 on the GPU | 2 nm | [0.000623703, 0.000625610] | 9.537e-07 mm | 1,780 | 0.48 s |
| float32 on the processor | 20 nm | [0.000610352, 0.000629425] | 9.537e-06 mm | 1,162 | 0.01 s |

The closed form lies in each enclosure. The mark allows a half-width of 50 nm, which is
5e-05 mm. The GPU gives 0.95 nm.

## Limits (mark 174)

The limits of step #33 (`eval::evaluate_within`) go around the float32 path through one adaptor.
A tile is a tile of points. The lists of the moves are on the GPU as a whole.

| Run | The lists | A query | Limit forced | Tiles | Most taken | Answers that differ from the run without tiles |
|---|---|---|---|---|---|---|
| Small workload, stock, 3,000 points | 3,295,284 bytes | 56 bytes | 3,309,284 bytes | 12 of 250 points | 3,309,284 bytes | 0 |
| Large workload, stock, 10,000 points | 76,485,684 bytes | 56 bytes | 76,520,684 bytes | 16 of 625 points | 76,520,684 bytes | 0 |

On the large workload all 10,000 points came from the GPU and 0 from the reference, with 0
faults.

**Planted faults**, between the GPU and the layer, at tiles 0, 5 and 11: the GPU is lost, or it
gives answers that are 1 mm off and says nothing. 6 faults planted, 6 reported, wrong answers
that left 0. After a fault the GPU is not asked again, and the reference answers the rest.

**Too little room.** One query more than the bytes allow: the engine refuses and says memory is
short. No room for the lists: there is no engine, the reference answers every point, and the
answer says "not enough memory".

## Both compilers (mark 175), the format check and the full runs

| Check | Result |
|---|---|
| MSVC, all tests | **639 of 639 pass**, 812 s |
| clang-cl, all tests | **639 of 639 pass**, 606 s |
| The same bits from both (mark 175) | The tree of the small workload with 2,000 answers and ranges gives `a52ab20f0b03bbca` from MSVC and from clang-cl. It is pinned in the test |
| The pinned bits of milestone 1 | unchanged: the cusp, `40330028f7640000` and `40330028f7680000` after 3,532 boxes, from both compilers |
| The format check | passes, 280 files |
| The layering check | passes. `gpu` may now use `sweep`, and the float32 kernel holds no name of rounding outside `core/interval_math.h` |
| Linux, on GitHub | **not run for this milestone**, because nothing of it is pushed. The run for milestone 1 (commit `d7c01dbe4`) ended in success |

The suite had 626 tests after milestone 1. The 13 new ones are 7 in `tests/cull_test.cpp`, 5 in
`tests/float32_test.cpp` and 1 in `tests/interval_test.cpp`. The three tests of the GPU ran on
the GTX 1080. Where there is no GPU they are skipped and say so.

The full run with MSVC took 1,631 s after milestone 1 and takes 812 s now, with 13 tests more.
What changed in between is the step outward of G99 and the index of the moves. Their shares
were not measured apart. The list of slow tests (`tests/slow_tests.txt`) was taken again
from both runs: 42 tests take 5 s or more, where 73 did. With MSVC those 42 take 559 s and the
other 597 take 252 s.

One thing about the build, not about the engine: the first build of this stretch failed in the
link step, out of memory. Other programs held most of the memory, the cap of `tools/gentle.ps1`
came out at 2.0 GB, and many jobs ran at once. With three jobs at a time
(`CMAKE_BUILD_PARALLEL_LEVEL=3`) it passes.

## Faults found on the way

- **The rounded box was first taken as 0 away for a point in it.** That is not a lower bound: a
  point deep in a stage is far below 0. Two tests caught it at once. The lower end of an answer
  was -0 where the truth was -3.57 mm, and the check of mark 169 counted 1,042 nearer entries on
  the small workload. The check exists for this (G100).
- **The first run on the GPU took 687.5 µs a point.** A few points in the sweep of the holder
  asked every entry of the holder. The bound inside a box (the third row of the table above)
  mended it for the reference and for the GPU alike.
- **Stepping a number outward was most of the cost of interval arithmetic.** Every interval
  operation called `nextafter`. The step is now made on the bits (G99). It gives the same number
  for every input, tested on the special values and on 4,000,000 random patterns of bits, and
  the tests of the cuts ran about four times faster after it.
- **On the processor the float32 search for the cusp did not end when asked for 2 nm.** It
  stopped at its limit of 4,000,000 boxes after 53 s, with a half-width of 7.689e-06 mm, and
  said it was not complete. The ranges of the processor are one step wider than those of the
  GPU. The test on the processor asks for 20 nm. The test on the GPU asks for 2 nm.

## What is not built

- **A stock of any shape on the float32 path.** It answers a block that is a box, less one swept
  solid, and the swept solid alone (G103). Any other stock is answered by the float64 reference.
- **Gradient, record of the face, and witness on the GPU.** The GPU gives a range and the move
  and stage that won. It certifies a side only from its own range (G102). Where its range holds
  zero, the answer is bound-only.
- **Tiling of the moves.** The limits tile the points. The lists of the moves must fit the GPU
  as a whole, or the reference answers and says why (G104).
- **The service and the viewer** do not reach any of this yet. Nothing of Phase 2 is in the
  viewer.
- **Arcs** (C3), **tapered and barrel stages** (#15), **measured tools** (#13).
- **The RTX 5070** was not run. The numbers of the GPU here are for the GTX 1080.
- **Left for later, each for a reason** (G106): a second, cheaper bound for the walk, and lists
  of moves for each cell of space.

## What waits for the owner

- **The word to commit and push this milestone.** Nothing of it is committed. Linux runs only
  after a push.
- **The start of milestone 3.** Its first step is #34, requirements as code. Before it starts:
  its draft marks ([specs/STEP_34.md](../specs/STEP_34.md)), and which kinds of requirement
  come first. Answered before (U59):
  requirements go in a file of their own, and the baseline for the second part of #20 is the
  fastest other system that can be reached.
- **Before C3:** the travel and the rotary ranges of the machine, its work offsets and tool
  table, and where tools come from until #13.
- **The limits of memory and time for each kind of job** are the owner's to set (#33).
- **The RTX 5070.** `fg_c2_raster --no-check` gives the numbers of a GPU. It took 30 s here.
  It can be run on the other computer, if its numbers are wanted.
- **From before:** the two open items of P6 and the drawing of flat faces (A11), the review of
  marks 94 to 145, the targets of #8, and the questions of #23 and #24. C8 is answered, yes to
  both (U39). C9 was dropped by the owner (U45). The gate, G1, is confirmed at the stop before
  milestone 4.

## While the last runs were going: boundaries for milestone 3 (2026-12-11)

The owner asked in chat what a simulation does again for every move, whether derivatives are
used on a cut, and about second derivatives for finish. The answers are in this report: the
index is built for a whole program at once, no cut is drawn yet, the GPU gives no gradient,
and curvature is refused on a cut surface. The owner then set what milestone 3 holds
(`DECISIONS.md`, U60, and X9). It is plan only: C3, C4, #16, the first part of #21 and #10
have new planned items in [ROADMAP.md](../ROADMAP.md), with draft marks in
[specs/C3.md](../specs/C3.md), [specs/STEP_21.md](../specs/STEP_21.md),
[specs/STEP_16.md](../specs/STEP_16.md) and section #10 of
[specs/PHASE_1_5.md](../specs/PHASE_1_5.md). No code was written for it.

## Every file changed or added in this milestone

**New, the engine:**

- `include/fieldgeom/sweep/move_index.h`, `src/sweep/move_index.cpp`: the index of the moves, a
  tree of rounded boxes.
- `include/fieldgeom/sweep/kernel32.h`: the float32 kernel of a cut, compiled by the processor
  and by the GPU.
- `include/fieldgeom/sweep/packed.h`, `src/sweep/packed.cpp`: the float32 lists the kernel
  reads, made from the reference, and the kernel run on the processor.
- `include/fieldgeom/gpu/sweep_engine.h`, `src/gpu/sweep_engine.cu`,
  `src/gpu/sweep_engine_none.cpp`: the kernel on the GPU, and its stand-in where there is no
  CUDA.
- `include/fieldgeom/process/float32.h`, `src/process/float32.cpp`: the float32 path as an
  evaluator, so the limits of step #33 go around it.

**New, tests and benchmark:**

- `tests/cull_test.cpp`: marks 168, 169 (small workload), 170 and 175, the tree, planes against
  chords, the support of a stage.
- `tests/float32_test.cpp`: the float32 path on the processor, and marks 172, 173 and 174 on
  the GPU.
- `bench/c2_raster.cpp`: the program `fg_c2_raster`, marks 169 and 171 at full size and the
  float32 and GPU numbers of the large workload.

**Changed, the engine:**

- `include/fieldgeom/core/interval_math.h`: a step outward made on the bits.
- `include/fieldgeom/sweep/profile.h`, `src/sweep/profile.cpp`: the farthest point of a stage in
  a direction (`stage_support`).
- `include/fieldgeom/sweep/sweep.h`, `src/sweep/sweep.cpp`: the planes for moves that are not
  level, the chords kept as `chord_move_sweep`, entries with rounded boxes, the walk of the
  tree, `asked`, `first_move_in`, and the forms that ask every entry.
- `include/fieldgeom/query/query.h`, `src/query/query.cpp`: `highest_point` with any function
  that gives a range over a box.

**Changed, tests and build:**

- `tests/cut_support.h`: the dome workload and the random scenes, shared by tests and benchmark.
- `tests/interval_test.cpp`: the step outward against `nextafter`.
- `tests/stock_test.cpp`: follows the new way to count what was asked.
- `tests/slow_tests.txt`: the list of slow tests, taken again from a full run.
- `CMakeLists.txt`, `tests/CMakeLists.txt`, `bench/CMakeLists.txt`, `cmake/FgCuda.cmake`: the
  new files, the new program, and the second GPU source.
- `tools/check_layering.cmake`: `gpu` may use `sweep`.

**Documents:**

- New: `docs/reports/PHASE_2_M2.md` (this page).
- New, for U60: `docs/specs/STEP_16.md`, `docs/specs/STEP_21.md`. New, for the start of
  milestone 3: `docs/specs/STEP_34.md`, the draft marks of #34.
- Changed, for U60: `docs/specs/C3.md`, `docs/specs/PHASE_1_5.md` (section #10).
- Changed: `docs/specs/C2.md`, `docs/ROADMAP.md`, `docs/TASKS.md`, `docs/DECISIONS.md` (G95 to
  G106, U59 as answered, U60 and X9), `docs/ARCHITECTURE.md` (sections 2, 7.4, 8, 11 and 17),
  `docs/REFERENCES.md`, `docs/OPEN_QUESTIONS.md`, `docs/reports/PHASE_2_M1.md` (the Linux run),
  `README.md`, `CLAUDE.md`.
