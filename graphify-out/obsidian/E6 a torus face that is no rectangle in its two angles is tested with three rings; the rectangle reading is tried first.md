---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 356"
location: "L208"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_356
---

# E6: a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L10 | **A node whose removal would leave a Boolean with too few inputs cannot be removed alone.** A feature whose maker or face node is gone is not an error in a file: it is the state "missing" | The graph's rules are not relaxed for the feature layer. A file must be able to hold a model that waits for a repair | Cheap |

Open in VS Code: [docs/DECISIONS.md:208](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:208)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[trim.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_356