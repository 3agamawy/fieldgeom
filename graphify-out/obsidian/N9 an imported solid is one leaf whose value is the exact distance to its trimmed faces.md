---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L101"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# N9: an imported solid is one leaf whose value is the exact distance to its trimmed faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Exact on both sides and every value keeps its face; no tessellation and no Boolean expression

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N8 | **GPU backend: CUDA 12.x, behind the backend interface** (needs your approval to install, asked when P3 is next) | The only GPU here is an NVIDIA GTX 1080. CUDA offers arithmetic with a chosen rounding direction, which interval bounds on the GPU need. CUDA 13 dropped this card, so 12.x is the ceiling | Moderate, the interface isolates it |

Open in VS Code: [docs/DECISIONS.md:104](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:104)
<!-- context:end -->

## Connections
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `semantically_similar_to` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `semantically_similar_to` [INFERRED]
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity