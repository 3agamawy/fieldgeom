---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 133"
location: "L131"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_133
---

# R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |

Open in VS Code: [docs/DECISIONS.md:145](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:145)
<!-- context:end -->

## Connections
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - `references` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - `semantically_similar_to` [INFERRED]
- [[extent_of()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_133