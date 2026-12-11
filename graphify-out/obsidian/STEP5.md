---
source_file: "docs/reports/STEP5.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# STEP5.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/STEP5.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP5.md) · 214 lines

Recent commits:

- 2026-12-07 · `6f082e73d` · Docs: review of step 5, all three stages
- 2026-12-07 · `8a668d4ec` · Docs: step 5, stage 3
- 2026-12-07 · `995d6a2df` · docs: step 5 stage 2 measured
- 2026-12-07 · `5a634ac3d` · docs: step 5 stage 1 measured, and what the GPU work is for (U25 to U29)

### Full text

#### Step 5: the engine on the GPU

Started 2026-12-07 (`DECISIONS.md`, U25). Three stages: 1. preparing a part on the GPU, 2. keeping
the data there and solving the leftover points there, 3. `fg view` and `fg probe` using it. The
marks of step 4 hold for all of them (`specs/STEP4.md`): no wrong answer, at most 0.001 mm stated
error, speed measured.

##### Stage 1: preparing a part

Seconds to cut a part into bricks, GTX 1080 against i7-8700K.

| Part (faces) | Before, 12 threads | Now, 12 threads | Now, GPU | GPU against before | GPU against now |
|---|---|---|---|---|---|
| `nist_ctc_04_asme1_rd` (517) | 9.9 | 1.20 | 0.34 | 29x | 3.5x |
| `nist_ctc_02_asme1_rc` (663) | 20.5 | 3.62 | 0.96 | 21x | 3.8x |
| `t5hard_sprocket_U_a_orig` (2,924) | 8.2 | 1.20 | 0.32 | 25x | 3.7x |
| `t3med_double_simplex_sprocket_gt` (1,626) | 7.0 | 0.96 | 0.26 | 27x | 3.8x |
| `grooved_shaft` (753) | 63.0 | 11.96 | 1.57 | 40x | 7.6x |

GPU times are the middle one of three. Both run the same steps and build the same bits. Still on
the processor, and not in the table: reading the file and setting up its faces (0.04 to 0.24 s) and
filling the tables for the GPU (0.01 to 0.26 s).

**Correct and precise: pass.** Both compilers pass 379 of 379 tests. 0 wrong in 2,000,000 checked points of these five parts, and the
largest stated error is 0.00065 mm. Then 150 more public parts, every ninth of the
public folders: 9 have no field to cut up (a face without a box, or not closed), and the other 141
gave 0 wrong in 281 runs of 20,000 checked points, the same bits on both, and a largest stated error
of 0.00057 mm. (One run of the 282 hit the time limit in the slow reference.) Half of these parts
are prepared in 0.02 s or less on the GPU, the slowest in 0.39 s.

**What limits it.** The work is spread over about 20 small steps, and none takes more than a fifth
of the time. The two steps in float64 take 17% (measured on `nist_ctc_04_asme1_rd`). About a fifth
there is the processor handing out steps, which a better GPU will not shrink much. How a newer GPU
does is not measured.

**Not better yet.** The memory is as high as before (2.7 GB for the shaft). The points beside
spline and ellipse edges still go back to the processor (0.29% and 0.37% on
`nist_ctc_02_asme1_rc`): that is stage 2. On the fixture `wedge` 29% go back, 24.5% before.

##### Stage 2: simulations on the GPU

A simulation is one motion of a tool: 1,024 places over the part, seen from one of 1,000 sides. At
each place the tool comes down until its tip touches. The body is 32 balls: tip, shank and holder.
The GPU gives back one score for each simulation: the least clearance with its bound, where it is,
the way out, and how many places cut in.

| Part | GPU, simulations a second | Processor, 8 of 12 threads | GPU against that |
|---|---|---|---|
| `nist_ctc_04_asme1_rd` | 3,480 | 843 | 4.1x |
| `t3med_double_simplex_sprocket_gt` | 4,174 | 1,030 | 4.1x |
| `t5hard_sprocket_U_a_orig` | 3,413 | 874 | 3.9x |

With all 12 threads, measured before the computer was limited (`tools/gentle.ps1`):
`nist_ctc_04_asme1_rd` 3,446 against 1,091 (3.2x), `nist_ctc_02_asme1_rc` 1,351 against 602 (2.2x).
With finer paths of 16,384 places the GPU does 296 to 329 simulations a second on the three parts
of the table, 4.4x to 5.1x the 8 threads.

**Correct: pass.** Both compilers pass 383 of 383 tests. The scores of the GPU and the processor
are the same bits in every run, with one engine and with two that share the work. In the tests 760
motions are held against the reference asked about every ball, and every true clearance is inside
the stated range. The answers behind the scores: 0 wrong in 6,000,000 checked points of these three
parts, largest stated error 0.00065 mm.

**Leftover points**, the share that goes back to the processor, at points anywhere around the part:

| Part | Before | Now |
|---|---|---|
| `nist_ctc_02_asme1_rc` | 0.29% | 0.0002% |
| `slope_rect_frame_f70_gt` | 8.8% | 0.039% |
| `t2med_bearing_retainer_cap_orig` | 2.65% | 0.56% |
| `t2med_helical_gear_gt` | 0.68% | 0.0004% |

They are not all solved on the GPU. But a point that is left over says how far the surface is at
least, and a simulation asks the reference only where that point could be the nearest place: 9 of
1,024,000 places on `nist_ctc_04_asme1_rd`, 0.007 of 0.29 s.

**What limits it.** Asking the reference takes 0.007 of 0.29 s. The other 0.28 s is taken to be the
GPU's own work, so a faster GPU or more of them should help nearly in full. Neither is measured:
the GPU's work was not timed apart from the processor's work around it, there is one GPU here,
and two engines on it only show that the split is right.

**Not better yet.** On `nist_ctc_02_asme1_rc`, which has 34 faces that are not evaluated, 981 of
1,000 scores are a range and not a number. `grooved_shaft` was not run: the computer does not have
the memory for it. `nist_ctc_02_asme1_rc` needs more than 5 GB in this check. A cylinder made of
balls is only as good as its cover. Exact tool shapes belong to Phase 2.

##### Stage 3: the commands, and every solid of a file

`fg view` draws the shaded surface on the GPU (`--no-gpu` turns that off) and says which one drew
it. `fg probe --gpu` answers many points there. Without that flag it gives every bit of the
reference, as before. All solids of a file are answered together, each in its place.

Seconds on top of loading the file, GTX 1080 against 8 threads of an i7-8700K:

| File (solids) | Shaded surface, before | Now, processor | Now, GPU | GPU against before |
|---|---|---|---|---|
| a small test part (1) | 10.3 | 6.4 | 1.8 | 5.8x |
| `nist_ctc_04_asme1_rd` (1) | 43.4 | 29.7 | 6.0 | 7.2x |
| `t5hard_sprocket_U_a_orig` (1) | 9.5 | 5.3 | 1.4 | 7.0x |
| `topup_rot_pulley_rotate_X90_orig` (9) | 111.8 | 116.4 | 3.5 | 32x |

| File (solids) | Slices, before | Now | 100,000 probes, before (1 thread) | Now, 8 threads | Now, GPU |
|---|---|---|---|---|---|
| a small test part (1) | 0.44 | 0.42 | 2.9 | 1.1 | 0.8 |
| `nist_ctc_04_asme1_rd` (1) | 0.68 | 0.61 | 4.8 | 1.4 | 1.1 |
| `t5hard_sprocket_U_a_orig` (1) | 0.46 | 0.47 | 3.9 | 1.2 | 1.0 |
| `topup_rot_pulley_rotate_X90_orig` (9) | 6.42 | 0.64 | 39.3 | 8.5 | 1.3 |

The slices of one solid stay on the processor, with every bit. Those of several solids come from the
GPU. Of the time that is left for a surface, the GPU takes little: in one run of the small part 0.04
of 1.8 s for 540,000 points. The rest is our own code around it, on one thread.

**Correct: pass.** Both compilers pass 405 of 405 tests. In the new ones groups of solids that
stand apart, touch, cross, lie one in another or are the same twice are held against the reference
at 72,000 points, with 0 wrong, the same bits on both, and a largest stated error of 0.00063 mm.
(The group with one solid in another was added in the review below. Before it, this sentence
claimed that case without a test.) Then 60 other public parts: 56 ran, with 0 wrong in 2,240,000
checked points, the same bits on both, and a largest stated error of 0.00068 mm. Two have no field
to cut up, one hit the time limit in the slow reference, and one
(`user_bevel_gear_dim1_compute_gt`) stopped with no reason on record. Where two faces are equally
near, the GPU may name the other one: 78 of 25,000 points, and each time the named face is there.

**Where solids meet.** A point that is nearly on two touching solids, or inside two at once, goes to
the reference: near a contact the nearest face may lie inside the other solid. In the tests, where
half the points are pulled to the surfaces, that is 2% to 7% of them, 29% when one solid lies in
another, and 41% when the same solid stands in the same place twice.

**Leftover points.** Where float32 cannot tell whether a point faces the inside of a face, float64 is
now asked, on the GPU, in a second run over those points only. In the first run it would have made
everything a fifth slower.

| Part | Left over, before | Now | Simulations a second, before | Now |
|---|---|---|---|---|
| `t2med_bearing_retainer_cap_orig` | 0.56% | 0.012% | 145 | 2,130 |
| `nist_ctc_04_asme1_rd` | | 0.001% | 3,480 | 3,280 to 3,360 |
| `t3med_double_simplex_sprocket_gt` | | 0% | 4,174 | 4,180 to 4,230 |
| `t5hard_sprocket_U_a_orig` | | 0% | 3,413 | 3,220 to 3,310 |

That retainer has a face that ends in a sliver between two arcs of 20.550 and 20.564 mm. Seen from
the leftover points the two arcs are 0.0002 to 0.0003 mm apart where the sliver ends, and they say
opposite things. Float32 allows itself 0.0004 to 0.0007 mm there (ten such points were printed in
stage 2), so it could not tell which arc is nearer. Of the points that got a second look in the
tests, 2,869 of 3,166 were answered, all of them right.

**Simulations against several solids** (a part with its fixture) give the same bits on the GPU and
the processor, and the least clearance to any of them. How fast that is was not measured.

**Not better yet.** Gears with many freeform faces (`t2med_helical_gear_gt`,
`user_bevel_gear_dim1_compute_gt`) run out of memory on the way to the GPU, under the 3 GB that a
job may take on this computer. Whether that limit or the GPU's own memory stopped them was not
looked into, and they were not tried without the limit. The processor then draws them, in 26 and
28 s, and the command says so. Parts that are designed here are not on the GPU
(`OPEN_QUESTIONS.md`, B12).

##### Review of all three stages

Done on 2026-12-07 with a second model, at your request: the code that decides what is certified,
the tests, and every number of this report against the output of the runs. Measured again: the
tests, and after the correction below the GPU columns of the stage 3 table, which hold.

**The numbers hold.** Each figure in the tables above was found in the output of a run: the build
times, the simulations a second, the leftover shares, the test totals, the 141 parts of stage 1 and
the 60 of stage 3.

**Corrected.**

- The engine stated too small an error for answers from the GPU (`fg view`, `fg probe --gpu`,
  `within_mm`). For the gaps of a file it added one gap. The bricks are proven with the allowance
  of the reference, which is about two. So a stated error was too small by one gap: 2e-15 mm on the
  test files, but 0.00006 mm on `t5hard_sprocket_U_a_orig`, 0.0003 mm on `nist_ctc_04_asme1_rd`,
  0.0026 mm on `t3med_double_simplex_sprocket_gt` and 0.077 mm on `nist_ctc_02_asme1_rc`. It also
  counted that one gap against the error a caller allows, where mark 41 puts the allowed error on
  top of the gaps of the file. Both are put right (`DECISIONS.md`, G31). No distance changes, and
  the GPU still answers all 100,000 points of each part of the table. The tests judge with the
  right allowance, so they could not see it.
- The test of several solids had no limit on the share of points left to the reference. A kernel
  that answered nothing would have passed. It has a limit now.
- A solid lying wholly in another was reported as tested and was not. It is now: 8,000 points, 0
  wrong, 29% left to the reference, the same bits on both.
- Four sentences above said more than was measured, and say so now: that case, why one part of
  the 60 did not run, why the two gears do not reach the GPU, and how much of a simulation run is
  the GPU's own work.

**Read and found right.** How several solids are joined: an answer is certified only outside all
of them or away from every other one. The second look: the nearest piece of the whole boundary
decides, and every face has one boundary list. The boxes that let a far solid be skipped contain
the solid. On a torus the rule of the nearest boundary piece holds at any distance.

**Open.**

- No test file has gaps: the largest measured one is 2e-15 mm. The allowance for gaps is only
  exercised by the public parts of the sweeps.
- The second look runs over up to 262,144 points at once, with up to 2,048 boundary pieces a face.
  Whether such a run always stays under the two seconds that Windows allows was not measured.
- Simulations cannot be called from outside the tests and the speed check (`OPEN_QUESTIONS.md`,
  B15). An engine without a GPU asks the slow reference (B16).
- For the shaded surface every cell keeps a list of all solids, so that memory grows with cells
  times solids.
- Preparing a part for the GPU inside a job cannot be cancelled halfway. On the parts of stage 1
  it takes 0.3 to 1.6 s. Starting the GPU for the first job comes on top and was not timed apart.

###### Where the time goes

All measured in stages 2 and 3. What each points to was not tried.

| Measured | It points to |
|---|---|
| A command with 100,000 points takes 0.6 to 1.2 s on top of loading. One point alone takes 0.2 to 0.6 s: the GPU is started and the part prepared. The other 0.4 to 0.7 s goes into 100,000 lines of text, read and written. The GPU's own answering is 60 to 170 million points a second, copies counted | An engine that stays loaded, asked without text in between, and simulations that can be called (B15) |
| Bricks on the processor: 17 to 28 million points a second on the 8 processors that tests may use. The reference: 0.07 to 0.15 | Bricks on the processor where there is no GPU (B16) |
| On slices the GPU alone does 330 to 570 million points a second, and 140 to 170 with the copies to and from it | Memory that the GPU reads directly, 8 bytes back in place of 32 where only the distance is wanted, grid points made on the GPU |
| On points anywhere the GPU alone does 78 to 100 million a second, a quarter to a seventh of its speed on slices | Sorting the points by place before they are sent |
| Of 1.8 s for a shaded surface the GPU takes 0.04 s. The rest is one thread of our own code | The surface code on several threads |
| Simulations: the kernel for several solids ran one solid a fifth slower than the kernel for one, also with its turn skipped. Float64 code in the first run cost another fifth, although hardly a point used it | What a kernel carries costs more than what it computes. Timing the GPU's work apart, then a profiler: memory, registers or float64 |
| 325 MB for the 544,188 cells of `nist_ctc_04_asme1_rd`: about 620 bytes a cell, of which the cell itself is 40 | Lists shared between neighbouring cells |
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Step 5 the engine on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84