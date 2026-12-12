---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L147"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_225
---

# F3: a solid names itself by a content id, the SHA-256 of a canonical dump of everything its answers depend on

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | N14 | **On the GPU, ranges may be formed from the value at the cell centre and the rate bound alone (Barbier 2025). Replacing far parts of a tree by a constant may classify cells but never answers a certified query** | Cheaper than interval kernels on the GPU with about the same pruning. The second half keeps certified results exact | Cheap, decided again with measurements in P3 |

Open in VS Code: [docs/DECISIONS.md:147](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:147)
<!-- context:end -->

## Connections
- [[face_set.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_225