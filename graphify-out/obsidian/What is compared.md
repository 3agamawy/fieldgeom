---
source_file: "docs/specs/STEP4.md"
type: "document"
community: "Community 220"
location: "L17"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_220
---

# What is compared

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsSTEP4|docs/specs/STEP4.md]] › Step 4: the GPU speed check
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

Open in VS Code: [docs/specs/STEP4.md:17](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEP4.md:17)
<!-- context:end -->

## Connections
- [[Step 4 the GPU speed check_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_220