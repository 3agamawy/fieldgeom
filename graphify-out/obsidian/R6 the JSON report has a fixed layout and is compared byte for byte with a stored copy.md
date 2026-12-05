---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Inspect Report Contract"
location: "L131"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Inspect_Report_Contract
---

# R6: the JSON report has a fixed layout and is compared byte for byte with a stored copy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Any change in what the reader makes of a file shows as a diff

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R6 | **The JSON report has a fixed layout and is compared byte for byte with a stored copy per test file.** `FG_UPDATE_REPORTS=1` rewrites the copies after a deliberate change | Any change in what the reader makes of a file shows up as a diff to read | Cheap |

Open in VS Code: [docs/DECISIONS.md:131](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:131)
<!-- context:end -->

## Connections
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - `references` [INFERRED]
- [[StoredReport]] - `references` [INFERRED]
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - `references` [INFERRED]
- [[report_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Inspect_Report_Contract