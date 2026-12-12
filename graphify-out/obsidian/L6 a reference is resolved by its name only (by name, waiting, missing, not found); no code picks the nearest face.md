---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L188"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L6: a reference is resolved by its name only (by name, waiting, missing, not found); no code picks the nearest face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F8 | **What an assembly gets wrong is reported, not dropped in silence: a use that closes a cycle or names a missing component is left out, a part that nothing places is kept at the root, and more than 200,000 placed solids are refused** | A small hostile file can otherwise expand without end | Cheap |

Open in VS Code: [docs/DECISIONS.md:188](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:188)
<!-- context:end -->

## Connections
- [[P2 criterion 27 names and status; a reference is never silently moved to something else]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31