---
source_file: "docs/reports/STEP5.md"
type: "document"
community: "Community 206"
location: "L155"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_206
---

# Review of all three stages

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEP5|docs/reports/STEP5.md]] › Step 5: the engine on the GPU
> **Review of all three stages**
>
> Done on 2026-12-07 with a second model, at your request: the code that decides what is certified,
> the tests, and every number of this report against the output of the runs. Measured again: the
> tests, and after the correction below the GPU columns of the stage 3 table, which hold.
>
> **The numbers hold.** Each figure in the tables above was found in the output of a run: the build
> times, the simulations a second, the leftover shares, the test totals, the 141 parts of stage 1 and
> the 60 of stage 3.
>
> **Corrected.**
>
> - The engine stated too small an error for answers from the GPU (`fg view`, `fg probe --gpu`,
>   `within_mm`). For the gaps of a file it added one gap. The bricks are proven with the allowance
>   of the reference, which is about two. So a stated error was too small by one gap: 2e-15 mm on the
>   test files, but 0.00006 mm on `t5hard_sprocket_U_a_orig`, 0.0003 mm on `nist_ctc_04_asme1_rd`,
>   0.0026 mm on `t3med_double_simplex_sprocket_gt` and 0.077 mm on `nist_ctc_02_asme1_rc`. It also
>   counted that one gap against the error a caller allows, where mark 41 puts the allowed error on
>   top of the gaps of the file. Both are put right (`DECISIONS.md`, G31). No distance changes, and
>   the GPU still answers all 100,000 points of each part of the table. The tests judge with the
>   right allowance, so they could not see it.
> - The test of several solids had no limit on the share of points left to the reference. A kernel
>   that answered nothing would have passed. It has a limit now.
> - A solid lying wholly in another was reported as tested and was not. It is now: 8,000 points, 0
>   wrong, 29% left to the reference, the same bits on both.
> - Four sentences above said more than was measured, and say so now: that case, why one part of
>   the 60 did not run, why the two gears do not reach the GPU, and how much of a simulation run is
>   the GPU's own work.
>
> **Read and found right.** How several solids are joined: an answer is certified only outside all
> of them or away from every other one. The second look: the nearest piece of the whole boundary
> decides, and every face has one boundary list. The boxes that let a far solid be skipped contain
> the solid. On a torus the rule of the nearest boundary piece holds at any distance.
>
> **Open.**
>
> - No test file has gaps: the largest measured one is 2e-15 mm. The allowance for gaps is only
>   exercised by the public parts of the sweeps.
> - The second look runs over up to 262,144 points at once, with up to 2,048 boundary pieces a face.
>   Whether such a run always stays under the two seconds that Windows allows was not measured.
> - Simulations cannot be called from outside the tests and the speed check (`OPEN_QUESTIONS.md`,
>   B15). An engine without a GPU asks the slow reference (B16).
> - For the shaded surface every cell keeps a list of all solids, so that memory grows with cells
>   times solids.
> - Preparing a part for the GPU inside a job cannot be cancelled halfway. On the parts of stage 1
>   it takes 0.3 to 1.6 s. Starting the GPU for the first job comes on top and was not timed apart.
>
> **Where the time goes**
>
> All measured in stages 2 and 3. What each points to was not tried.
>
> | Measured | It points to |
> |---|---|
> | A command with 100,000 points takes 0.6 to 1.2 s on top of loading. One point alone takes 0.2 to 0.6 s: the GPU is started and the part prepared. The other 0.4 to 0.7 s goes into 100,000 lines of text, read and written. The GPU's own answering is 60 to 170 million points a second, copies counted | An engine that stays loaded, asked without text in between, and simulations that can be called (B15 …
> | Bricks on the processor: 17 to 28 million points a second on the 8 processors that tests may use. The reference: 0.07 to 0.15 | Bricks on the processor where there is no GPU (B16) |
> | On slices the GPU alone does 330 to 570 million points a second, and 140 to 170 with the copies to and from it | Memory that the GPU reads directly, 8 bytes back in place of 32 where only the distance is wanted, grid points made on the GPU |
> | On points anywhere the GPU alone does 78 to 100 million a second, a quarter to a seventh of its speed on slices | Sorting the points by place before they are sent |
> | Of 1.8 s for a shaded surface the GPU takes 0.04 s. The rest is one thread of our own code | The surface code on several threads |
> | Simulations: the kernel for several solids ran one solid a fifth slower than the kernel for one, also with its turn skipped. Float64 code in the first run cost another fifth, although hardly a point used it | What a kernel carries costs more than what it computes. Timing the GPU's work apart, then a profiler: memory, registers or float64 |
> | 325 MB for the 544,188 cells of `nist_ctc_04_asme1_rd`: about 620 bytes a cell, of which the cell itself is 40 | Lists shared between neighbouring cells |

Open in VS Code: [docs/reports/STEP5.md:155](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP5.md:155)
<!-- context:end -->

## Connections
- [[Step 5 the engine on the GPU]] - `contains` [EXTRACTED]
- [[Where the time goes]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_206