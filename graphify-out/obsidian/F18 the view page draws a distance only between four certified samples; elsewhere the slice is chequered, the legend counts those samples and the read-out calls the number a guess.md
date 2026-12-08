---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 228"
location: "L162"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_228
---

# F18: the view page draws a distance only between four certified samples; elsewhere the slice is chequered, the legend counts those samples and the read-out calls the number a guess

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F8 | **What an assembly gets wrong is reported, not dropped in silence: a use that closes a cycle or names a missing component is left out, a part that nothing places is kept at the root, and more than 200,000 placed solids are refused** | A small hostile file can otherwise expand without end | Cheap |

Open in VS Code: [docs/DECISIONS.md:162](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:162)
<!-- context:end -->

## Connections
- [[A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered]] - `rationale_for` [EXTRACTED]
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[view_page()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_228