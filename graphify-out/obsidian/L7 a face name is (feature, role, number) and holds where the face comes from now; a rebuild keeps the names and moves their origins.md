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
> | F9 | **Jobs are typed: `ImportJob`, `LoadJob` and `EvalJob` each give their own result, and only after success. The facade is interface 0.2.0.** A batch is evaluated in pieces of 1,024 points per worker and cancelled between pieces | A caller cannot read a result of the wrong kind or of a job that did not succeed. The samples do not depend on the number of threads (tested) | Cheap |

Open in VS Code: [docs/DECISIONS.md:189](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:189)
<!-- context:end -->

## Connections
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31