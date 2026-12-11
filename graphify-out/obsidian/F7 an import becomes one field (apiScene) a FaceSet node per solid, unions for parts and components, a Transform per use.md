---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 183"
location: "L151"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_183
---

# F7: an import becomes one field (api::Scene): a FaceSet node per solid, unions for parts and components, a Transform per use

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R7 | **An import job runs on its own thread, polls for cancel, and publishes its result only if it succeeds** | `ARCHITECTURE.md` section 12. A thread pool can replace the threads behind the same interface | Cheap |

Open in VS Code: [docs/DECISIONS.md:151](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:151)
<!-- context:end -->

## Connections
- [[As built in step 2 an import becomes one field, apiScene]] - `references` [INFERRED]
- [[Scene]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_183