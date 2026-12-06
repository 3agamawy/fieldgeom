---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "B-spline Forms"
location: "L132"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/B-spline_Forms
---

# R7: an import job runs on its own thread, polls for cancel and publishes its result only on success

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R6 | **The JSON report has a fixed layout and is compared byte for byte with a stored copy per test file.** `FG_UPDATE_REPORTS=1` rewrites the copies after a deliberate change | Any change in what the reader makes of a file shows up as a diff to read | Cheap |

Open in VS Code: [docs/DECISIONS.md:135](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:135)
<!-- context:end -->

## Connections
- [[ImportJob]] - `rationale_for` [INFERRED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `semantically_similar_to` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/B-spline_Forms