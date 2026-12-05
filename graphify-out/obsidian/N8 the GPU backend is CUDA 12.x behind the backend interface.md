---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "GPU Plan and Thesis Check"
location: "L100"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/GPU_Plan_and_Thesis_Check
---

# N8: the GPU backend is CUDA 12.x behind the backend interface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The only GPU is a GTX 1080; CUDA offers directed rounding; CUDA 13 dropped this card

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N7 | **Culling is value-preserving: a primitive is dropped only when ranges prove it cannot win** | Makes "identical with and without culling" true by construction | Moderate |

Open in VS Code: [docs/DECISIONS.md:103](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:103)
<!-- context:end -->

## Connections
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - `references` [INFERRED]
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `semantically_similar_to` [INFERRED]
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/GPU_Plan_and_Thesis_Check