---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 308"
location: "L132"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_308
---

# R6: the JSON report has a fixed layout and is compared byte for byte with a stored copy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Any change in what the reader makes of a file shows as a diff

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P5 | **Each plan item gets a spec with pass criteria in plain language before it starts, and a report with every measured number when it ends** | Brief sections 5 and 8 |

Open in VS Code: [docs/DECISIONS.md:132](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:132)
<!-- context:end -->

## Connections
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - `references` [INFERRED]
- [[StoredReport]] - `references` [INFERRED]
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - `references` [INFERRED]
- [[report_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_308