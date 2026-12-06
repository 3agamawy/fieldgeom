---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 109"
location: "L155"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_109
---

# F12: what fg probe prints: value, side, error bound, status, gradient, the name of the surface, the closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F12 | **`fg probe` prints the value with the fewest digits that give the same number back, the side, the error bound, the status, the gradient, the part, the face and the occurrence. The closest point is given for a single point only. Exit code 2 when the model has errors or no field** | The same numbers a test compares. A list of points stays one line each | Cheap |

Open in VS Code: [docs/DECISIONS.md:155](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:155)
<!-- context:end -->

## Connections
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - `references` [INFERRED]
- [[probe.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_109