---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Bounding Box Reach"
location: "L130"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Bounding_Box_Reach
---

# R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R5 | **Bounding boxes hold vertices and edges: exact along lines, circles and ellipses, within a stated chord tolerance along B-splines.** Faces that can bulge beyond their edges are counted, not guessed | An honest box today. The exact box of such faces comes with the field (P2, P5) | Cheap |

Open in VS Code: [docs/DECISIONS.md:130](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:130)
<!-- context:end -->

## Connections
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - `references` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - `semantically_similar_to` [INFERRED]
- [[extent_of()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Bounding_Box_Reach