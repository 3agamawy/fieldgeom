---
source_file: "docs/reports/STEP5.md"
type: "document"
community: "Community 206"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_206
---

# STEP5.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/STEP5.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP5.md) · 145 lines

Recent commits:

- 2026-12-07 · `8a668d4e` · Docs: step 5, stage 3
- 2026-12-07 · `995d6a2d` · docs: step 5 stage 2 measured
- 2026-12-07 · `5a634ac3` · docs: step 5 stage 1 measured, and what the GPU work is for (U25 to U29)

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

**What limits it.** The GPU's own work is over 90% of the time (0.28 of 0.31 s), so a faster GPU or
more of them should help nearly in full. That is not measured: there is one GPU here, and two
engines on it only show that the split is right.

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

**Correct: pass.** Both compilers pass 405 of 405 tests. In the new ones groups of solids that stand apart, touch, cross, lie in
each other or are the same twice are held against the reference at 64,000 points, with 0 wrong, the
same bits on both, and a largest stated error of 0.00063 mm. Then 60 other public parts: 56 ran, with
0 wrong in 2,240,000 checked points, the same bits on both, and a largest stated error of 0.00068 mm.
Two have no
field to cut up, one hit the time limit in the slow reference and one the memory limit. Where two faces are equally near, the GPU may name the
other one: 78 of 25,000 points, and each time the named face is there.

**Where solids meet.** A point that is nearly on two touching solids, or inside two at once, goes to
the reference: near a contact the nearest face may lie inside the other solid. In the tests, where
half the points are pulled to the surfaces, that is 2% to 7% of them, and 41% when the same solid
stands in the same place twice.

**Leftover points.** Where float32 cannot tell whether a point faces the inside of a face, float64 is
now asked, on the GPU, in a second run over those points only. In the first run it would have made
everything a fifth slower.

| Part | Left over, before | Now | Simulations a second, before | Now |
|---|---|---|---|---|
| `t2med_bearing_retainer_cap_orig` | 0.56% | 0.012% | 145 | 2,130 |
| `nist_ctc_04_asme1_rd` | | 0.001% | 3,480 | 3,280 to 3,360 |
| `t3med_double_simplex_sprocket_gt` | | 0% | 4,174 | 4,180 to 4,230 |
| `t5hard_sprocket_U_a_orig` | | 0% | 3,413 | 3,220 to 3,310 |

That retainer has a face that ends in a sliver between two arcs of 20.550 and 20.564 mm. Of the
points that got a second look in the tests, 2,869 of 3,166 were answered, all of them right.

**Simulations against several solids** (a part with its fixture) give the same bits on the GPU and
the processor, and the least clearance to any of them. How fast that is was not measured.

**Not better yet.** Gears with many freeform faces (`t2med_helical_gear_gt`,
`user_bevel_gear_dim1_compute_gt`) do not fit on the GPU with the 3 GB this computer could spare. The
processor then draws them, in 26 and 28 s, and the command says so. Parts that are designed here are
not on the GPU (`OPEN_QUESTIONS.md`, B12).
<!-- context:end -->

## Connections
- [[Step 5 the engine on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_206