---
source_file: "docs/specs/FREEFORM_GPU.md"
type: "document"
community: "Community 351"
location: "L112"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_351
---

# Result, 2026-12-09 (viewer fixes, item 9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FREEFORM_GPU|docs/specs/FREEFORM_GPU.md]] › Freeform faces on the GPU › The search in the engine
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
> | Twisted drill | 11 | out of memory | 16.7% / 17.7% (processor's bricks) | a trim cannot be told 9.5%, a box is near 8.2% | no number |
> | Pan head screw | 9 | 0.023 s | 0% / 0% | | 176 / 227 |
> | Cotter pin | 7 | 0.495 s | 0.71% / 0.86% | a box is near 0.855% | 51 / 96 |
> | Worm screw | 11 | out of memory | 0.20% / 0.35% (processor's bricks) | no side 0.234%, a box is near 0.083%, a trim 0.032% | no number |
>
> "Out of memory" here is the memory limit of `tools/gentle.ps1`, which the card's memory counts
> against on this computer (item 4 of the viewer fixes measured the same: the card had 6.4 GB free).
> The speed check builds the whole part on the card; the engine itself takes such a part to the card
> a part of space at a time since item 4. The twisted drill is the worst part, as in the trial: its
> points near trims that float32 cannot decide and near pieces that are not proven go to the
> processor.

Open in VS Code: [docs/specs/FREEFORM_GPU.md:112](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/FREEFORM_GPU.md:112)
<!-- context:end -->

## Connections
- [[The search in the engine]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_351