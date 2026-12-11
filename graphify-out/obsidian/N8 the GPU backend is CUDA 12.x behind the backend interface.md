---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 73"
location: "L101"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_73
---

# N8: the GPU backend is CUDA 12.x behind the backend interface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The only GPU is a GTX 1080; CUDA offers directed rounding; CUDA 13 dropped this card

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S2 | **Modules and dependency order as in `ARCHITECTURE.md` section 2** | Keeps the model (graph) free of evaluation code and keeps the cache, sweep method and backend replaceable, as the brief requires | Expensive once M2 exists |

Open in VS Code: [docs/DECISIONS.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:101)
<!-- context:end -->

## Connections
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - `references` [INFERRED]
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `semantically_similar_to` [INFERRED]
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_73