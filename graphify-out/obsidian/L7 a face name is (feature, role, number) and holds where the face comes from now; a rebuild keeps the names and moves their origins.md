---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 148"
location: "L188"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_148
---

# L7: a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L7 | **A face name is (feature, role, number) and holds where the face comes from now (node, face).** Rebuilding a feature from other nodes keeps its names and moves their origins, in one command | Whatever refers to "the wall of H1" still finds it after the hole became a counterbored one | Medium |

Open in VS Code: [docs/DECISIONS.md:188](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:188)
<!-- context:end -->

## Connections
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_148