---
source_file: "docs/reports/STEP5.md"
type: "document"
community: "Community 206"
location: "L40"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_206
---

# Stage 2: simulations on the GPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEP5|docs/reports/STEP5.md]] › Step 5: the engine on the GPU
> **Stage 2: simulations on the GPU**
>
> A simulation is one motion of a tool: 1,024 places over the part, seen from one of 1,000 sides. At
> each place the tool comes down until its tip touches. The body is 32 balls: tip, shank and holder.
> The GPU gives back one score for each simulation: the least clearance with its bound, where it is,
> the way out, and how many places cut in.
>
> | Part | GPU, simulations a second | Processor, 8 of 12 threads | GPU against that |
> |---|---|---|---|
> | `nist_ctc_04_asme1_rd` | 3,480 | 843 | 4.1x |
> | `t3med_double_simplex_sprocket_gt` | 4,174 | 1,030 | 4.1x |
> | `t5hard_sprocket_U_a_orig` | 3,413 | 874 | 3.9x |
>
> With all 12 threads, measured before the computer was limited (`tools/gentle.ps1`):
> `nist_ctc_04_asme1_rd` 3,446 against 1,091 (3.2x), `nist_ctc_02_asme1_rc` 1,351 against 602 (2.2x).
> With finer paths of 16,384 places the GPU does 296 to 329 simulations a second on the three parts
> of the table, 4.4x to 5.1x the 8 threads.
>
> **Correct: pass.** Both compilers pass 383 of 383 tests. The scores of the GPU and the processor
> are the same bits in every run, with one engine and with two that share the work. In the tests 760
> motions are held against the reference asked about every ball, and every true clearance is inside
> the stated range. The answers behind the scores: 0 wrong in 6,000,000 checked points of these three
> parts, largest stated error 0.00065 mm.
>
> **Leftover points**, the share that goes back to the processor, at points anywhere around the part:
>
> | Part | Before | Now |
> |---|---|---|
> | `nist_ctc_02_asme1_rc` | 0.29% | 0.0002% |
> | `slope_rect_frame_f70_gt` | 8.8% | 0.039% |
> | `t2med_bearing_retainer_cap_orig` | 2.65% | 0.56% |
> | `t2med_helical_gear_gt` | 0.68% | 0.0004% |
>
> They are not all solved on the GPU. But a point that is left over says how far the surface is at
> least, and a simulation asks the reference only where that point could be the nearest place: 9 of
> 1,024,000 places on `nist_ctc_04_asme1_rd`, 0.007 of 0.29 s.
>
> **What limits it.** Asking the reference takes 0.007 of 0.29 s. The other 0.28 s is taken to be the
> GPU's own work, so a faster GPU or more of them should help nearly in full. Neither is measured:
> the GPU's work was not timed apart from the processor's work around it, there is one GPU here,
> and two engines on it only show that the split is right.
>
> **Not better yet.** On `nist_ctc_02_asme1_rc`, which has 34 faces that are not evaluated, 981 of
> 1,000 scores are a range and not a number. `grooved_shaft` was not run: the computer does not have
> the memory for it. `nist_ctc_02_asme1_rc` needs more than 5 GB in this check. A cylinder made of
> balls is only as good as its cover. Exact tool shapes belong to Phase 2.
>

Open in VS Code: [docs/reports/STEP5.md:40](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP5.md:40)
<!-- context:end -->

## Connections
- [[Step 5 the engine on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_206