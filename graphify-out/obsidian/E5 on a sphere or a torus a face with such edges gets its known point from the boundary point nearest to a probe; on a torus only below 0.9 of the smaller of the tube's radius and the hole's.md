---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 12"
location: "L207"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_12
---

# E5: on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L11 | **Every face of the shape is either in a feature (named by it, or under one of its makers) or listed as unrecognised.** An import starts with every face unrecognised. Recognising features in an import is not built | P2 criterion 28: nothing is left unaccounted for, and nothing is claimed that was not declared | Cheap |

Open in VS Code: [docs/DECISIONS.md:207](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:207)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_12