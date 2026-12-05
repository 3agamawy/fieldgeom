---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Job Progress"
location: "L132"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Job_Progress
---

# R7: an import job runs on its own thread, polls for cancel and publishes its result only on success

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R7 | **An import job runs on its own thread, polls for cancel, and publishes its result only if it succeeds** | `ARCHITECTURE.md` section 12. A thread pool can replace the threads behind the same interface | Cheap |

Open in VS Code: [docs/DECISIONS.md:132](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:132)
<!-- context:end -->

## Connections
- [[ImportJob]] - `rationale_for` [INFERRED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `semantically_similar_to` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Job_Progress