---
source_file: "docs/specs/FREEFORM_GPU.md"
type: "document"
community: "Community 351"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_351
---

# FREEFORM_GPU.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/FREEFORM_GPU.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/FREEFORM_GPU.md) · 152 lines

Recent commits:

- 2026-12-10 · `d6d66ff1a` · docs: F6 of the freeform GPU plan, measured
- 2026-12-09 · `c1bba184b` · Count the points the card leaves to the processor by reason
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `2e9e35cc4` · bench: the freeform trial as it passed, and its result
- 2026-12-08 · `f2ee3af02` · docs: freeform faces on the GPU, the trial and its pass marks

### Full text

#### Freeform faces on the GPU

Started 2026-12-08 on the user's word. Today a freeform face on the GPU is a set of boxes that say
"ask the processor" (`docs/ARCHITECTURE.md`, 4.10, and decision G42). So every simulation that comes
near such a face waits for the processor.

Three parts, each only if the one before it was worth it:

1. A trial: the search for the nearest point of a part's freeform faces, on the GPU, timed against
   the processor.
2. The search itself, in the engine.
3. Solids that overlap.

##### The trial

Both sides get the same job: the same parts, the same points, the distance to the freeform faces as
an interval that holds the exact one. The processor uses 8 threads. Points are taken all around the
part and within 1 mm of its freeform faces. Parts are public ones, easy and hard.

A point that the GPU cannot settle is handed back to the processor, and that time counts as the
GPU's.

| Mark | What is measured | Pass |
|---|---|---|
| T1 | The GPU's interval and the processor's overlap, at every point the GPU settles | no exception |
| T2 | How wide the settled intervals are | at most 0.0001 mm |
| T3 | Points handed back | at most 2% on the part in the middle; the worst part is reported |
| T4 | How many times faster the GPU is than 8 threads, with the points handed back counted in | see below |

T4 decides what comes next, on the part in the middle:

- 10 times or more: go on with part 2.
- 3 to 10 times: report, and the user decides.
- Less than 3 times: stop. Freeform faces stay on the processor.

The trial also measures how much of a whole answer the search is. If the rest (edges, inside or
outside) takes most of the time, a fast search alone does not help, and the report says so.

###### Result, 2026-12-08

GTX 1080 against 8 threads of an i7-8700K. One part from each family of the public benchmark that
has freeform faces, 11 in all. 300,000 points a run on the GPU, the first 5,000 of them compared with
the processor. Three of the 22 runs gave no number, because a limit of 280 s a part ended them (both
of the worm screw, one of the pan head screw). They count as the worst below.

| Mark | All around the part | Within 1 mm of the faces |
|---|---|---|
| T1, points where the two disagree | 0 | 0 |
| T2, the widest settled interval | 0.000087 mm | 0.0001 mm |
| T3, handed back, the part in the middle | 0.4% | 1.8% (0.1% of the runs that ended) |
| T4, times faster, the part in the middle | 12.1 | 13.3 |

| Part | Handed back, around / near | Times faster, around / near |
|---|---|---|
| Helical gear | 0.34% / 1.8% | 84 / 30 |
| Torsion spring | 0.19% / 0.01% | 55 / 26 |
| Bevel gear | 0.004% / 0.03% | 35 / 31 |
| Coil spring | 0.57% / 0.004% | 18 / 13 |
| Rivet | 0.10% / 4.6% | 16 / 3.4 |
| Sloped frame | 0.01% / 0.1% | 12 / 28 |
| Sloped nut | 0.42% / 0.03% | 5.3 / 27 |
| Twisted drill | 6.3% / 3.3% | 2.0 / 5.3 |
| Pan head screw | 44% / no number | 1.0 / no number |
| Cotter pin | 60% / 18% | 1.0 / 1.1 |
| Worm screw | no number | no number |

What else it showed:

- The processor's method copied to the GPU was not worth it: 1 to 2 times faster on a bevel gear, and
  up to 18% handed back. What works is to cut the faces beforehand into small pieces of one kind
  (`bench/freeform_trial.h`). The first 5 parts tried were also used to find that form, so for them
  the numbers are not a blind test.
- How well a piece stands in for the face is measured at 81 places here, not proven. The engine needs
  the proof.
- On the processor the search is the smaller part of a whole answer: 3% to 39% of the time (cotter pin aside), where the
  nearest edge is known beforehand, as it was here. The edges and the question inside or outside take
  the rest. So the GPU has to give the whole answer, as it does for the other faces. A fast search
  that still waits for the processor gains little.
- On the cotter pin the processor's whole answer is faster than the search alone: other faces are
  nearer, and in the trial they were left out. In the engine such points cost less.

##### The search in the engine

A piece of a freeform face becomes one more kind of entry in the list of a brick, beside planes,
cylinders and edges. The GPU then gives the whole answer (distance, nearest face, side) near a
freeform face as it does near any other. What cannot be proven for a piece stays a box that says
"ask the processor". Solids whose surface passes through itself stay on the processor until part 3.

How finely a face is cut. A piece is cut until it is within 0.00005 mm of the face and its second
derivatives change little over it. Where the parameters of a face run unevenly, as on many blends,
the second rule alone can ask for thousands of pieces on a face of a few millimetres. So a face gets
about as many pieces as its share of the solid: at most the larger of 1,024 and 200,000 times the
square of its size over the size of the solid. A face that wants more is cut again with a looser
limit on its second derivatives, up to four times, the last time with none. A point near a piece
whose second derivatives change more is found by searching, or else left to the processor: never a
wrong answer, only a slower one. `Patch.ASmallFaceGetsFewPiecesHoweverItsParameterRuns` holds it.

The same public parts as in the trial, and the solids of `tests/patch_test.cpp` that are written
once with exact and once with freeform surfaces. Points all around the part and within 1 mm of its
faces.

| Mark | What is measured | Pass |
|---|---|---|
| F1 | Every answer the GPU certifies holds the processor's, side included | no exception |
| F2 | The stated error of an answer | below 0.001 mm, as for every other face |
| F3 | The processor's bricks and the GPU's | the same bits |
| F4 | Points left to the processor, the part in the middle | at most 2% |
| F5 | Whole answers a second, GPU with the points left to the processor, against 8 threads: the part in the middle | at least 10 times |
| F6 | Parts without a freeform face | at most 5% slower than today |
| F7 | Building the bricks on the GPU, the part in the middle | at most 5 s |

###### Result, 2026-12-09 (viewer fixes, item 9)

Measured with `fg_speed_check --points 300000 --check 20000 --reference 20000 --threads 8 --near`,
one part at a time under `tools/gentle.ps1` (3.0 GB for everything), GTX 1080 against 8 threads of
an i7-8700K. One public part of each family of the trial; the trial did not record its files, so
these may be other members of the same families: `t2med_` where the family has one, else the first
`_gt` file by name (`slope_rect_frame_f130_gt`, `slope_hex_nut_f130_gt`,
`t3medplus_cotter_pin_rot_diag45_gt`, `t3medplus_worm_screw_compound_y90_z45_gt`). Each run asks
300,000 points all around the part, 300,000 in slices through it and 300,000 near its faces, and
checks 20,000 of each against the processor's reference. The table gives "around" and "near".

| Mark | Measured | Pass? |
|---|---|---|
| F1 | 0 wrong of 600,000 checked (30 runs of 20,000, on the 10 parts that have bricks) | yes |
| F2 | widest bound 0.000334 mm, plus the file's gaps (at most 0.0000334 mm) | yes |
| F3 | the bricks built on the card are the processor's bits on all 7 parts that went there, and 0 answers of 6.3 million differ | yes, on those 7 |
| F4 | to the processor, the part in the middle (11 parts, a part without a number counted as the worst): 0.092% around, 0.097% near | yes |
| F5 | whole answers a second against 8 threads, the part in the middle (counted the same way): 158 times around, 131 times near | yes |
| F6 | 2026-12-10, against `2e9e35cc4` (the commit before the freeform pieces), four public parts, old and new in turns, the middle of 3 runs (5 for `t5hard_sprocket_U_a_orig`): whole answers -4.5% to +1.3%, building on the GPU -2.4% to +2.4%. The GPU's kernel alone is 6 to 7% slower on 2 of the 4 parts. Before the kernels were split by `kPatches`, whole answers were 14 to 32% slower | yes, for whole answers |
| F7 | building on the card: at most 0.495 s on the 7 parts that went there | yes, on those 7 |

| Part | Faces | On the card | To the processor, around / near | Why (near) | Times the reference, around / near |
|---|---|---|---|---|---|
| Helical gear | 353 | built in 0.294 s | 0% / 0.0037% | no side | 227 / 131 |
| Torsion spring | 5 | 0.128 s | 0.092% / 0.097% | a box is near 0.091%, no side 0.006% | 206 / 282 |
| Bevel gear | 197 | out of memory | 0.105% / 0.166% (processor's bricks) | a box is near 0.105%, no side 0.060% | no number |
| Coil spring | 5 | no number: 4 solids, the first has no bricks (the coils overlap) | | | |
| Rivet | 3 | 0.002 s | 0% / 0% | | 167 / 203 |
| Sloped frame | 18 | 0.021 s | 0% / 0% | | 158 / 205 |
| Sloped nut | 17 | 0.023 s | 0% / 0% | | 217 / 277 |
| Twisted drill | 11 | out of memory | 16.7% / 17.7% (processor's bricks) | a trim cannot be told 9.5%, a box is near 8.2% | no number |
| Pan head screw | 9 | 0.023 s | 0% / 0% | | 176 / 227 |
| Cotter pin | 7 | 0.495 s | 0.71% / 0.86% | a box is near 0.855% | 51 / 96 |
| Worm screw | 11 | out of memory | 0.20% / 0.35% (processor's bricks) | no side 0.234%, a box is near 0.083%, a trim 0.032% | no number |

"Out of memory" here is the memory limit of `tools/gentle.ps1`, which the card's memory counts
against on this computer (item 4 of the viewer fixes measured the same: the card had 6.4 GB free).
The speed check builds the whole part on the card; the engine itself takes such a part to the card
a part of space at a time since item 4. The twisted drill is the worst part, as in the trial: its
points near trims that float32 cannot decide and near pieces that are not proven go to the
processor.
<!-- context:end -->

## Connections
- [[Freeform faces on the GPU]] - `contains` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_351