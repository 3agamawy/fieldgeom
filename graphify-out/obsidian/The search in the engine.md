---
source_file: "docs/specs/FREEFORM_GPU.md"
type: "document"
community: "Community 359"
location: "L82"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_359
---

# The search in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FREEFORM_GPU|docs/specs/FREEFORM_GPU.md]] › Freeform faces on the GPU
> **The search in the engine**
>
> A piece of a freeform face becomes one more kind of entry in the list of a brick, beside planes,
> cylinders and edges. The GPU then gives the whole answer (distance, nearest face, side) near a
> freeform face as it does near any other. What cannot be proven for a piece stays a box that says
> "ask the processor". Solids whose surface passes through itself stay on the processor until part 3.
>
> How finely a face is cut. A piece is cut until it is within 0.00005 mm of the face and its second
> derivatives change little over it. Where the parameters of a face run unevenly, as on many blends,
> the second rule alone can ask for thousands of pieces on a face of a few millimetres. So a face gets
> about as many pieces as its share of the solid: at most the larger of 1,024 and 200,000 times the
> square of its size over the size of the solid. A face that wants more is cut again with a looser
> limit on its second derivatives, up to four times, the last time with none. A point near a piece
> whose second derivatives change more is found by searching, or else left to the processor: never a
> wrong answer, only a slower one. `Patch.ASmallFaceGetsFewPiecesHoweverItsParameterRuns` holds it.
>
> The same public parts as in the trial, and the solids of `tests/patch_test.cpp` that are written
> once with exact and once with freeform surfaces. Points all around the part and within 1 mm of its
> faces.
>
> | Mark | What is measured | Pass |
> |---|---|---|
> | F1 | Every answer the GPU certifies holds the processor's, side included | no exception |
> | F2 | The stated error of an answer | below 0.001 mm, as for every other face |
> | F3 | The processor's bricks and the GPU's | the same bits |
> | F4 | Points left to the processor, the part in the middle | at most 2% |
> | F5 | Whole answers a second, GPU with the points left to the processor, against 8 threads: the part in the middle | at least 10 times |
> | F6 | Parts without a freeform face | at most 5% slower than today |
> | F7 | Building the bricks on the GPU, the part in the middle | at most 5 s |
>
> **Result, 2026-12-09 (viewer fixes, item 9)**
>
> Measured with `fg_speed_check --points 300000 --check 20000 --reference 20000 --threads 8 --near`,
> one part at a time under `tools/gentle.ps1` (3.0 GB for everything), GTX 1080 against 8 threads of
> an i7-8700K. One public part of each family of the trial; the trial did not record its files, so
> these may be other members of the same families: `t2med_` where the family has one, else the first
> `_gt` file by name (`slope_rect_frame_f130_gt`, `slope_hex_nut_f130_gt`,
> `t3medplus_cotter_pin_rot_diag45_gt`, `t3medplus_worm_screw_compound_y90_z45_gt`). Each run asks
> 300,000 points all around the part, 300,000 in slices through it and 300,000 near its faces, and
> checks 20,000 of each against the processor's reference. The table gives "around" and "near".
>
> | Mark | Measured | Pass? |
> |---|---|---|
> | F1 | 0 wrong of 600,000 checked (30 runs of 20,000, on the 10 parts that have bricks) | yes |
> | F2 | widest bound 0.000334 mm, plus the file's gaps (at most 0.0000334 mm) | yes |
> | F3 | the bricks built on the card are the processor's bits on all 7 parts that went there, and 0 answers of 6.3 million differ | yes, on those 7 |
> | F4 | to the processor, the part in the middle (11 parts, a part without a number counted as the worst): 0.092% around, 0.097% near | yes |
> | F5 | whole answers a second against 8 threads, the part in the middle (counted the same way): 158 times around, 131 times near | yes |
> | F6 | 2026-12-10, against `2e9e35cc4` (the commit before the freeform pieces), four public parts, old and new in turns, the middle of 3 runs (5 for `t5hard_sprocket_U_a_orig`): whole answers -4.5% to +1.3%, building on the GPU -2.4% to +2.4%. The GPU's kernel alone is 6 to 7% slower on 2 of the 4 parts. Before the kernels were split by `kPatches`, whole answers were 14 to 32% slower | yes, for wh …
> | F7 | building on the card: at most 0.495 s on the 7 parts that went there | yes, on those 7 |
>
> | Part | Faces | On the card | To the processor, around / near | Why (near) | Times the reference, around / near |
> |---|---|---|---|---|---|
> | Helical gear | 353 | built in 0.294 s | 0% / 0.0037% | no side | 227 / 131 |
> | Torsion spring | 5 | 0.128 s | 0.092% / 0.097% | a box is near 0.091%, no side 0.006% | 206 / 282 |
> | Bevel gear | 197 | out of memory | 0.105% / 0.166% (processor's bricks) | a box is near 0.105%, no side 0.060% | no number |
> | Coil spring | 5 | no number: 4 solids, the first has no bricks (the coils overlap) | | | |
> | Rivet | 3 | 0.002 s | 0% / 0% | | 167 / 203 |
> | Sloped frame | 18 | 0.021 s | 0% / 0% | | 158 / 205 |
> | Sloped nut | 17 | 0.023 s | 0% / 0% | | 217 / 277 |
>
> *… 11 more lines in the source.*

Open in VS Code: [docs/specs/FREEFORM_GPU.md:82](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/FREEFORM_GPU.md:82)
<!-- context:end -->

## Connections
- [[Freeform faces on the GPU]] - `contains` [EXTRACTED]
- [[Result, 2026-12-09 (viewer fixes, item 9)]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_359