---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Step 1 Commands and Report"
location: "L131"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Step_1_Commands_and_Report
---

# R6: the JSON report has a fixed layout and is compared byte for byte with a stored copy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Any change in what the reader makes of a file shows as a diff

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R5 | **Bounding boxes hold vertices and edges: exact along lines, circles and ellipses, within a stated chord tolerance along B-splines.** Faces that can bulge beyond their edges are counted, not guessed | An honest box today. The exact box of such faces comes with the field (P2, P5) | Cheap |

Open in VS Code: [docs/DECISIONS.md:134](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:134)
<!-- context:end -->

## Connections
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - `references` [INFERRED]
- [[StoredReport]] - `references` [INFERRED]
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - `references` [INFERRED]
- [[report_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Step_1_Commands_and_Report