---
source_file: "docs/specs/STEP4.md"
type: "document"
community: "Community 220"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_220
---

# Step 4: the GPU speed check

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsSTEP4|docs/specs/STEP4.md]]
> **Step 4: the GPU speed check**
>
> Started 2026-12-06 (`DECISIONS.md`, U24). Scope: `COST_PLAN.md`, step 4. Results:
> `reports/STEP4.md`.
>
> **Question.** At the same error bound, how much faster does the graphics card answer "how far is
> this point from the part, and is it inside" than all cores of the processor?
>
> **Pass marks**
>
> | # | Mark | Pass |
> |---|---|---|
> | 40 | Correct | At every test point the card and the CPU reference agree within the error the card states. One miss fails the step |
> | 41 | Precise | That error is at most 0.001 mm, on top of any gaps in the file itself. Points the card cannot promise go back to the CPU reference, and that time counts against the card |
> | 42 | Speed | Measured, no pass or fail. The brief asks for about 10x later, at gate G1. Below about 3x the plan is rethought before the web viewer is built |
>
> **What is compared**
>
> - **The reference:** the float64 interval evaluator (`brep::FaceSet`). It is the truth, not the
>   rival: its bounds are much tighter, so its speed is not a comparison at equal error.
> - **The rival:** the same bricks and the same kernel (`brep/brick_kernel.h`) on all 12 threads of
>   the i7-8700K. The same arithmetic gives the same bits, so the error bound is equal by
>   construction.
> - **The card:** GeForce GTX 1080. Its time is given three ways: the card only, with both
>   transfers, and with the points that go back to the reference.
>
> **Points and parts**
>
> - 16 million points for each run, in two patterns: scattered at random in the part's box and a
>   fifth of its size around it, and slices of 1024 x 1024 through the same space.
> - 200,000 points of each run are checked against the reference.
> - Five large public parts. Your own files are not used.
> - A test holds the bricks to their bound on 19 of our own small parts, and another holds the card
>   to the processor's bits (`tests/bricks_test.cpp`).
>
> **Not in this step**
>
> The card is not yet used by `fg view`, `fg probe` or the engine API. Only the first solid of a
> file is covered. The bricks are built on the processor.

Open in VS Code: [docs/specs/STEP4.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEP4.md:1)
<!-- context:end -->

## Connections
- [[Not in this step]] - `contains` [EXTRACTED]
- [[Pass marks]] - `contains` [EXTRACTED]
- [[Points and parts]] - `contains` [EXTRACTED]
- [[What is compared]] - `contains` [EXTRACTED]
- [[specsSTEP4]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_220