---
source_file: "docs/reports/STEP5.md"
type: "document"
community: "Community 206"
location: "L87"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_206
---

# Stage 3: the commands, and every solid of a file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEP5|docs/reports/STEP5.md]] › Step 5: the engine on the GPU
> **Stage 3: the commands, and every solid of a file**
>
> `fg view` draws the shaded surface on the GPU (`--no-gpu` turns that off) and says which one drew
> it. `fg probe --gpu` answers many points there. Without that flag it gives every bit of the
> reference, as before. All solids of a file are answered together, each in its place.
>
> Seconds on top of loading the file, GTX 1080 against 8 threads of an i7-8700K:
>
> | File (solids) | Shaded surface, before | Now, processor | Now, GPU | GPU against before |
> |---|---|---|---|---|
> | a small test part (1) | 10.3 | 6.4 | 1.8 | 5.8x |
> | `nist_ctc_04_asme1_rd` (1) | 43.4 | 29.7 | 6.0 | 7.2x |
> | `t5hard_sprocket_U_a_orig` (1) | 9.5 | 5.3 | 1.4 | 7.0x |
> | `topup_rot_pulley_rotate_X90_orig` (9) | 111.8 | 116.4 | 3.5 | 32x |
>
> | File (solids) | Slices, before | Now | 100,000 probes, before (1 thread) | Now, 8 threads | Now, GPU |
> |---|---|---|---|---|---|
> | a small test part (1) | 0.44 | 0.42 | 2.9 | 1.1 | 0.8 |
> | `nist_ctc_04_asme1_rd` (1) | 0.68 | 0.61 | 4.8 | 1.4 | 1.1 |
> | `t5hard_sprocket_U_a_orig` (1) | 0.46 | 0.47 | 3.9 | 1.2 | 1.0 |
> | `topup_rot_pulley_rotate_X90_orig` (9) | 6.42 | 0.64 | 39.3 | 8.5 | 1.3 |
>
> The slices of one solid stay on the processor, with every bit. Those of several solids come from the
> GPU. Of the time that is left for a surface, the GPU takes little: in one run of the small part 0.04
> of 1.8 s for 540,000 points. The rest is our own code around it, on one thread.
>
> **Correct: pass.** Both compilers pass 405 of 405 tests. In the new ones groups of solids that
> stand apart, touch, cross, lie one in another or are the same twice are held against the reference
> at 72,000 points, with 0 wrong, the same bits on both, and a largest stated error of 0.00063 mm.
> (The group with one solid in another was added in the review below. Before it, this sentence
> claimed that case without a test.) Then 60 other public parts: 56 ran, with 0 wrong in 2,240,000
> checked points, the same bits on both, and a largest stated error of 0.00068 mm. Two have no field
> to cut up, one hit the time limit in the slow reference, and one
> (`user_bevel_gear_dim1_compute_gt`) stopped with no reason on record. Where two faces are equally
> near, the GPU may name the other one: 78 of 25,000 points, and each time the named face is there.
>
> **Where solids meet.** A point that is nearly on two touching solids, or inside two at once, goes to
> the reference: near a contact the nearest face may lie inside the other solid. In the tests, where
> half the points are pulled to the surfaces, that is 2% to 7% of them, 29% when one solid lies in
> another, and 41% when the same solid stands in the same place twice.
>
> **Leftover points.** Where float32 cannot tell whether a point faces the inside of a face, float64 is
> now asked, on the GPU, in a second run over those points only. In the first run it would have made
> everything a fifth slower.
>
> | Part | Left over, before | Now | Simulations a second, before | Now |
> |---|---|---|---|---|
> | `t2med_bearing_retainer_cap_orig` | 0.56% | 0.012% | 145 | 2,130 |
> | `nist_ctc_04_asme1_rd` | | 0.001% | 3,480 | 3,280 to 3,360 |
> | `t3med_double_simplex_sprocket_gt` | | 0% | 4,174 | 4,180 to 4,230 |
> | `t5hard_sprocket_U_a_orig` | | 0% | 3,413 | 3,220 to 3,310 |
>
> That retainer has a face that ends in a sliver between two arcs of 20.550 and 20.564 mm. Seen from
> the leftover points the two arcs are 0.0002 to 0.0003 mm apart where the sliver ends, and they say
> opposite things. Float32 allows itself 0.0004 to 0.0007 mm there (ten such points were printed in
> stage 2), so it could not tell which arc is nearer. Of the points that got a second look in the
> tests, 2,869 of 3,166 were answered, all of them right.
>
> **Simulations against several solids** (a part with its fixture) give the same bits on the GPU and
> the processor, and the least clearance to any of them. How fast that is was not measured.
>
> *… 8 more lines in the source.*

Open in VS Code: [docs/reports/STEP5.md:87](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP5.md:87)
<!-- context:end -->

## Connections
- [[Step 5 the engine on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_206