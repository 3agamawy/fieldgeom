---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 168"
location: "L102"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_168
---

# N9: an imported solid is one leaf whose value is the exact distance to its trimmed faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Exact on both sides and every value keeps its face; no tessellation and no Boolean expression

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S3 | **The graph is an immutable value. An edit returns a new version** | No hidden state, safe to share across threads, old versions stay valid for diff and undo | Moderate |

Open in VS Code: [docs/DECISIONS.md:102](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:102)
<!-- context:end -->

## Connections
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `semantically_similar_to` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `semantically_similar_to` [INFERRED]
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_168