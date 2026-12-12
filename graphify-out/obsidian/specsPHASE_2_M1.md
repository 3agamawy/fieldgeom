---
source_file: "docs/specs/PHASE_2_M1.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# specs/PHASE_2_M1.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/PHASE_2_M1.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/PHASE_2_M1.md) · 181 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers

### Full text

#### Phase 2, milestone 1: pass marks for C1 and steps #31, #32 and #33

The first milestone of Phase 2 ([[ROADMAP|ROADMAP.md]]). The owner ordered Phase 2 on
2026-12-11 in four milestones, the first being "Specs & Foundations (`#31`, `#32`, `#33`, `C1`)"
(`DECISIONS.md`, U57). As in Phase 1.5 (U51), the pass marks are written here by the writer
before each step is built, and the owner reviews them at the stop that ends the milestone. What
was measured is in [[reportsPHASE_2_M1|reports/PHASE_2_M1.md]]. **The owner accepted the
marks as written on 2026-12-11** (`DECISIONS.md`, U59).

Marks are numbered on from 145, the last mark of Phase 1.5.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

Rules for every step:

- The float64 reference on the processor comes first. Nothing of this milestone runs on the GPU:
  sweeps on the GPU come with C2, and the mark for them is set there.
- Every answer says certified, bound-only or unknown. A flag is raised only by a value whose bound
  proves it. "Cannot say" is an answer of its own.
- Measured and planned stay apart in every document. A number is written only when it was
  measured, with its conditions.
- Engine-made things are fields: stock, tool and fixture are built as fields, never through STEP.
- No B-rep modelling kernel, none of the approaches of X1 to X8, and no `LICENSE` file (U39, U45).
- Geometry modules hold no process terms (`tools/check_layering.cmake`, step #6). The shape of a
  tool and the places it takes are geometry. Feeds and speeds are not part of this milestone.
- At the end the whole suite runs with MSVC and with clang-cl, and the format check runs.

##### The tool: a nominal shape first, a measured one later

The owner's item 4 (U57): the early steps of Phase 2 use nominal tools, shaped so that a tool
measured on a presetter (#13, #14) plugs in late in the phase without a change of the sweep.

**What is built (`fieldgeom/sweep/profile.h`).** A tool is a stack of round stages about one
axis, given in `(r, z)`: `r` is the distance from the axis, `z` runs along it, and the tip is at
`z = 0`. A stage has a radius, a corner radius, a bottom and a top. Corner 0 is a flat end, corner
equal to the radius a ball end, anything between a bull nose. Three things make the later step
plug in:

- **Every number of a stage is an interval.** A nominal tool has thin ones. A measured tool has
  the widths of its measurement, and its distance is then the enclosure of the distances of every
  tool those numbers allow: the lower end belongs to the largest such tool, the upper end to the
  smallest. These are the two envelopes of #13.
- **Every stage says which zone of the tool it is**, with the roles the 64-bit record holds since
  step #1: cutting flute, shank, holder and so on. The record of a cut surface names the stage.
- **The distance to a stage is a closed form in `(r, z)`**, the same one for a point and for a
  box of points.

Not built: tapered and barrel stages (they come with #15), and the centre of a flat end that does
not cut.

##### C1. The cusp, and the tests that belong to sweeps

The case and the method are those of [[specsC1|C1.md]]: a cube of 20 mm, a ball end of radius 2 mm,
41 passes 0.1 mm apart with the tip at `z = 19`, and the height of the ridge between two passes,
which is `R - sqrt(R^2 - (s/2)^2)` = 0.000625097686779504 mm.

**What is built.**

- **The swept field (`fieldgeom/sweep/sweep.h`).** The field at a point is the least distance to
  the tool over every place the tool takes. A stage is convex, so its distance along a straight
  move is a convex function of the place. A level move (no change of `z`) has its least in closed
  form. Any other straight move is sampled where the least must be, and chords through
  neighbouring samples bound the function from below between them: the answer has both ends,
  whatever the samples were. The method sits behind an interface (`SweepMethod`), so that the
  method for curved moves can take its place with C3.
- **A sweep as a leaf of the graph.** The graph accepts a `Sweep` node, the compiler lowers it,
  and the record of a cut surface holds the role "swept cut", the move, the stage of the tool and
  the cut.
- **The certified height search (`query::highest_point`).** Not sampling. Boxes of the window
  are judged by the range of the field: a box that is certainly air is dropped, a box that is
  certainly material raises the floor. The search splits what could still hold the highest point
  until the enclosure is narrower than asked. The answer is an enclosure `[lo, hi]`.

| Mark | What is measured | Pass |
|---|---|---|
| 146 | The cusp height over the window `x` in [5, 15], `y` in [9, 11] | The closed form lies in the enclosure, the search is complete, and the half-width is at most 1 nm (the brief asks 50 nm) |
| 147 | Where the highest points are | In each of the 20 gaps of the window the enclosure holds the closed form, the height is found midway between the two passes within 0.0001 mm, and the point midway at the closed-form height is on the surface within 1e-9 mm |
| 148 | Provenance | At 400 points just under the cut surface, the record has the role "swept cut", names the nearest pass, and names the cutting stage of the tool |
| 149 | A ball sweeps a capsule | For random balls and straight moves, at points below the centres of the ball and outside the tool, the enclosure of the swept field holds the distance to the capsule within 1e-10 mm, its middle is within 1e-9 mm of it, and it is at most 1e-9 mm wide |
| 150 | The sweep against places along the move | For a ball end, a flat end and a bull nose on level, upright and slanted moves, the enclosure holds the least of an independent outline distance over places along the move, within 1e-8 mm (the search of the reference ends that near), and is at most 1e-9 mm wide |
| 151 | The same bits from both compilers | The two ends of the cusp enclosure are the same 64 bits from MSVC and from clang-cl. The bits are then pinned in the test |
| 152 | Ranges enclose | For 300 random sweeps and boxes, the field at 20 random points of the box lies in the range of the box. And the distance to one stage holds an independent outline distance at 20,000 points, with an enclosure at most 1e-12 mm wide |

The mark the old C1 text proposed for the float32 path on the GPU, 50 nm, is not part of this
milestone. It is set and measured with C2, where sweeps reach the GPU.

##### #31. Stock state, and what an answer may claim

**What is built (`fieldgeom/process/stock.h`).**

- **How the stock is held.** The stock is a node of a graph: the starting shape minus one swept
  solid for every cut, `max(A, -B)`. The field is in the coordinates of machine zero. The stock
  after move `i` is a state with the number `i`. State 0 is the starting shape. Every answer names
  the state it was made on.
- **What an answer may claim.** In the material, "how much is left here" is the true distance,
  with its error bound: certified. In the air, the distance to the material is a lower bound
  where two cuts meet or a ridge is nearest: bound-only. It is the true distance, certified, only
  where a point of the surface was found that near (a witness). `claim_of` gives one of three
  words: exact, at least, cannot say.
- **Limits.** `is_above` and `is_below` answer yes or no only where the bound of the value proves
  it, and "cannot say" everywhere else.
- **Leaving moves out.** A move whose box is certainly farther than the best answer so far is not
  asked. The lower end of every move is never below what its box says, so the answer is the same
  with and without it by construction, and a test shows it bit for bit.

| Mark | What is measured | Pass |
|---|---|---|
| 153 | In the material | At 1,500 points in a cube cut by a bull nose and a ball end (level, upright and slanted moves, crossing grooves, a plunge), every answer is certified, it is within its stated bound plus 1e-8 mm of an independent reference, and the widest bound is at most 1e-9 mm |
| 154 | In the air: the lower bound holds | At 600 points in what was cut away, a search of 80 tries per point finds no point of the stock nearer than the answer allows: 0 found |
| 155 | A cusp is not called exact | Above the ridge between two passes the answer is bound-only, says "at least", and is at most the true distance to the ridge. Above the middle of a groove it is certified and exact. Limits are answered yes or no only where proven |
| 156 | Leaving moves out changes no bit | For 1,000 points and 1,000 boxes on a cube with 60 wandering moves: value, bound, gradient, record and status are the same bits with moves left out and with every move asked. Moves are in fact left out |
| 157 | No certified answer without a witness | Every answer in the air that is certified comes with a box that holds a point of the surface, that point is on the reference surface within 1e-7 mm and as far away as the answer says, and the bound is at most 1e-8 mm. An answer without a witness is bound-only |
| 158 | Every move is a state | For each of the 8 states of a stock of 7 moves, the answers at 300 points are the same bits as those of a stock built with only those moves. Each answer names its state. A state that does not exist is refused with a code. A record of the second cut names its move among all seven |

Open, as before: where two cuts meet the answer in the air stays bound-only until #19 (Phase 3)
gives exact distances there. A closest point is not given for points in the material.

##### #32. Frames of several bodies

**What is built (`fieldgeom/process/frames.h`).**

- **A written chain of frames.** Every frame has a name and is placed in one other frame. The
  chain ends at machine zero. A fixture, a stock on it and a tilted work frame (a 3+2 setup) are
  frames like any other.
- **No mixing.** A point says which frame it is in, and so does a field. A point of one frame
  asked of a field of another is refused, and the message names both frames. Or, when the caller
  asks for it, the point is moved through the chain.
- **Precision rules.** A transform between two frames is kept in float64 as an enclosure: a map
  whose entries are intervals. A moved point lands in a box. The field is asked at the middle of
  the box, and the radius of the box is added to the error bound of the answer. A coordinate is
  never rounded to float32 here.
- **Cuts in any frame.** A cut is programmed in a frame of its own, with the tool's axis along
  that frame's `+z`. The stock holds every body by its chain of frames.

| Mark | What is measured | Pass |
|---|---|---|
| 159 | Far and tilted setups | The same stock, tool and moves 1,000, 10,000, 100,000 and 1,000,000 mm from machine zero, turned 30 degrees and with the work frame tilted 20 degrees, give at 1,500 points the answers of the setup at machine zero within the bounds the two state. No answer is unknown |
| 160 | How the bound grows | The widest stated bound at distance `D` is at most 1e-8 mm plus 64 steps of a float64 at `D` |
| 161 | Mixing is refused by name | A point of one frame asked of a field of another, without leave to move it, gives no answer and a diagnostic with the code `frames.mixed` that names both frames. A point already in the field's frame is not moved and gets nothing added |
| 162 | The check can fail | With the far points rounded to float32 first, more than half of the certified answers leave their bounds |
| 163 | Several placements | Two placements of one stock give the same answers at 800 points, each in its own frame: where both are certified, within the bounds the two state |

Open, the owner's to give: the travel the marks must cover and the rotary axes of the machine.
The marks above reach 1,000,000 mm, far beyond any machine, to show how the bound grows.

##### #33. Limits of memory and time

**What is built (`fieldgeom/eval/budget.h`).** A layer over any evaluator, `evaluate_within`:

- **Asked before it starts.** The fast evaluator states what it needs: bytes whatever the number
  of points, and bytes for every point. That is compared with the memory allowed before anything
  is sent.
- **Tiling.** A batch that does not fit is answered a tile of points at a time, as many as fit.
- **Fallback.** With no room for one point, or with no fast evaluator, the reference on the
  processor answers, and the result says why and which share came from where.
- **Time.** A job that passes its seconds, or is cancelled, stops with what it has. A point that
  was not done has the status unknown and the reason. It is never filled in.
- **Faults.** A fault the fast evaluator reports is caught. A silent one is found by asking the
  reference a few points of every tile again. Either way the tile is thrown away and answered by
  the reference, the fault is in the result, and the fast evaluator is not used again in that job.

| Mark | What is measured | Pass |
|---|---|---|
| 164 | Tiles give the bits of the whole run | 600 points of a stock with a sweep of 2,000 moves, under a limit with room for 50 points: 12 tiles, and 0 answers differ in any bit from the run that was not tiled. With no room for one point the reference answers all of it and says why |
| 165 | Out of time, or cancelled | Every point has its answer, the same bits as the whole run, or the reason it has none. A point without an answer is unknown. The shares add up to the batch |
| 166 | A planted fault | A fast evaluator that throws at a chosen tile, and one that answers 1 mm wrong and says nothing: each fault is reported, 0 wrong answers leave, and the fast evaluator is not asked again. With the recheck off the silent fault is not seen, which shows why the check is there |
| 167 | Time and memory are reported | The result gives the bytes needed, the most taken at once, the tiles, and the seconds |

**What this is not yet.** It is a layer that any evaluator can be put under. It is not wired into
the jobs of the service, and the fast evaluator in the tests is a stand-in that can be made to
fail: no sweep runs on the GPU before C2. The engine's own handling of a part too large for the
GPU (P6) is unchanged. The limits themselves, how much memory and how long for each kind of job,
are the owner's to set.

##### Not in this milestone

- Sweeps on the GPU, and culling at the scale of 500,000 cutter locations: C2 ([[C2|C2.md]]).
- Arcs, G-code, playback, the deviation map and the flags: C3 ([[C3|C3.md]]).
- A `Sweep` in a `.shape.json` file: the format of the file is frozen at version 1 (#5), and what
  a cut looks like in it is decided with the toolpath format (B10).
- Measured tools: #13 and #14, late in Phase 2 by the owner's word.
<!-- context:end -->

## Connections
- [[C2]] - `references` [EXTRACTED]
- [[C3]] - `references` [EXTRACTED]
- [[Phase 2, milestone 1 pass marks for C1 and steps 31, 32 and 33]] - `contains` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[reportsPHASE_2_M1]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84