---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L152"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# F9: jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F9 | **Jobs are typed: `ImportJob`, `LoadJob` and `EvalJob` each give their own result, and only after success. The facade is interface 0.2.0.** A batch is evaluated in pieces of 1,024 points per worker and cancelled between pieces | A caller cannot read a result of the wrong kind or of a job that did not succeed. The samples do not depend on the number of threads (tested) | Cheap |

Open in VS Code: [docs/DECISIONS.md:152](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:152)
<!-- context:end -->

## Connections
- [[As built in step 2 the facade is interface 0.2.0 and there is no Project yet]] - `references` [INFERRED]
- [[EvalJob]] - `rationale_for` [INFERRED]
- [[LoadJob]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity