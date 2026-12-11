---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 168"
location: "L106"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# N13: the in-trim test is three-valued (inside, outside, undecided), computed on intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S9 | **Imported data is stored beside the project by content hash, not inside the graph** | The model file stays small and comparable as text, and revisions share data | Moderate |

Open in VS Code: [docs/DECISIONS.md:106](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:106)
<!-- context:end -->

## Connections
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `semantically_similar_to` [INFERRED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168