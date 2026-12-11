---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 167"
location: "L153"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_167
---

# F9: jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R7 | **An import job runs on its own thread, polls for cancel, and publishes its result only if it succeeds** | `ARCHITECTURE.md` section 12. A thread pool can replace the threads behind the same interface | Cheap |

Open in VS Code: [docs/DECISIONS.md:153](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:153)
<!-- context:end -->

## Connections
- [[As built in step 2 the facade is interface 0.2.0 and there is no Project yet]] - `references` [INFERRED]
- [[EvalJob]] - `rationale_for` [INFERRED]
- [[LoadJob]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_167