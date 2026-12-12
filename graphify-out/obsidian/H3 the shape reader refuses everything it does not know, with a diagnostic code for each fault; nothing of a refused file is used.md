---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 18"
location: "L170"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_18
---

# H3: the shape reader refuses everything it does not know, with a diagnostic code for each fault; nothing of a refused file is used

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |

Open in VS Code: [docs/DECISIONS.md:170](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:170)
<!-- context:end -->

## Connections
- [[Reader_2]] - `rationale_for` [INFERRED]
- [[from_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_18