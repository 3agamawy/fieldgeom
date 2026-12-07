---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 119"
location: "L154"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_119
---

# F10: queries take the compiled program, not a scene object

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F9 | **Jobs are typed: `ImportJob`, `LoadJob` and `EvalJob` each give their own result, and only after success. The facade is interface 0.2.0.** A batch is evaluated in pieces of 1,024 points per worker and cancelled between pieces | A caller cannot read a result of the wrong kind or of a job that did not succeed. The samples do not depend on the number of threads (tested) | Cheap |

Open in VS Code: [docs/DECISIONS.md:154](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:154)
<!-- context:end -->

## Connections
- [[As built in step 2 probe, closest_point, slice_points and slice, all taking the compiled program]] - `references` [INFERRED]
- [[probe()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_119