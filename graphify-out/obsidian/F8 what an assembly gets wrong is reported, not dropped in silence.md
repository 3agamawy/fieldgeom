---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Expected Geometry Data"
location: "L151"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Expected_Geometry_Data
---

# F8: what an assembly gets wrong is reported, not dropped in silence

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F8 | **What an assembly gets wrong is reported, not dropped in silence: a use that closes a cycle or names a missing component is left out, a part that nothing places is kept at the root, and more than 200,000 placed solids are refused** | A small hostile file can otherwise expand without end | Cheap |

Open in VS Code: [docs/DECISIONS.md:151](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:151)
<!-- context:end -->

## Connections
- [[Builder_1]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Expected_Geometry_Data