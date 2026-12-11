---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 183"
location: "L148"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_183
---

# F4: PatchId.face of an imported solid is the index of the face in the part's model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |

Open in VS Code: [docs/DECISIONS.md:148](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:148)
<!-- context:end -->

## Connections
- [[PatchInfo]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_183