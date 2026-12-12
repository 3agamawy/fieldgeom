---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L189"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L7: a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F12 | **`fg probe` prints the value with the fewest digits that give the same number back, the side, the error bound, the status, the gradient, the part, the face and the occurrence. The closest point is given for a single point only. Exit code 2 when the model has errors or no field** | The same numbers a test compares. A list of points stays one line each | Cheap |

Open in VS Code: [docs/DECISIONS.md:189](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:189)
<!-- context:end -->

## Connections
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31