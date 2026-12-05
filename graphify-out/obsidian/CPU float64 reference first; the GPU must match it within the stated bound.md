---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L24"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# CPU float64 reference first; the GPU must match it within the stated bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - CPU reference implementation first, in float64. The GPU must match it within the stated bound.

Open in VS Code: [docs/PROJECT_BRIEF.md:24](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:24)
<!-- context:end -->

## Connections
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `references` [INFERRED]
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - `conceptually_related_to` [INFERRED]
- [[Decisions already made (brief section 2)]] - `references` [EXTRACTED]
- [[Design principles]] - `references` [INFERRED]
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `references` [EXTRACTED]
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - `references` [EXTRACTED]
- [[N4 the CPU reference evaluates points as degenerate intervals]] - `references` [INFERRED]
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - `references` [INFERRED]
- [[P2 B-rep to field, CPU float64 reference]] - `conceptually_related_to` [EXTRACTED]
- [[P3 GPU evaluation]] - `conceptually_related_to` [EXTRACTED]
- [[Step 4 GPU speed check at equal error bound]] - `references` [INFERRED]
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - `conceptually_related_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics