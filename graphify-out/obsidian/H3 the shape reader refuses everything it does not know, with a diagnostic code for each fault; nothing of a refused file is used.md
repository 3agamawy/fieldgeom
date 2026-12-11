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

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F12 | **`fg probe` prints the value with the fewest digits that give the same number back, the side, the error bound, the status, the gradient, the part, the face and the occurrence. The closest point is given for a single point only. Exit code 2 when the model has errors or no field** | The same numbers a test compares. A list of points stays one line each | Cheap |

Open in VS Code: [docs/DECISIONS.md:170](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:170)
<!-- context:end -->

## Connections
- [[Reader_1]] - `rationale_for` [INFERRED]
- [[from_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_18