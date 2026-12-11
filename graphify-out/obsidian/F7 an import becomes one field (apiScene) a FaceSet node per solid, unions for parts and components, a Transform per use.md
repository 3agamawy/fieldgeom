---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 172"
location: "L151"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_172
---

# F7: an import becomes one field (api::Scene): a FaceSet node per solid, unions for parts and components, a Transform per use

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R5 | **Bounding boxes hold vertices and edges: exact along lines, circles and ellipses, within a stated chord tolerance along B-splines.** Faces that can bulge beyond their edges are counted, not guessed | An honest box today. The exact box of such faces comes with the field (P2, P5) | Cheap |

Open in VS Code: [docs/DECISIONS.md:151](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:151)
<!-- context:end -->

## Connections
- [[As built in step 2 an import becomes one field, apiScene]] - `references` [INFERRED]
- [[Scene]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_172