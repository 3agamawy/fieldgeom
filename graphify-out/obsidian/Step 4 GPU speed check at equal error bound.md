---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L23"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/GPU_Plan_and_Thesis_Check
---

# Step 4: GPU speed check at equal error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> | Step | Deliverable | Est. hours | Est. cost |
> |---|---|---|---|
> | 4. GPU speed check | GPU against CPU at equal error bound on the imported part's field. Ask before installing CUDA | 5-9 | $130-234 |

Open in VS Code: [docs/COST_PLAN.md:23](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:23)

Groups it belongs to:

- The cost plan's four steps and the hard gate between the first two: with [[Step 1 finish P1, with the edge view (fg inspect and fg view)]], [[GATE S1 (hard) step 2 starts only when the user explicitly says so]], [[Step 2 P2 slimmed, with slices (fg probe)]], [[Step 3 finish the view]]
<!-- context:end -->

## Connections
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - `references` [INFERRED]
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[GPU figures from AMD (RX 9070 XT), TechPowerUp (RTX 5090) and the NVIDIA H200 datasheet; all illustrative until step 4 measures them]] - `references` [EXTRACTED]
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - `conceptually_related_to` [INFERRED]
- [[P3 GPU evaluation]] - `references` [INFERRED]
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - `cites` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/GPU_Plan_and_Thesis_Check