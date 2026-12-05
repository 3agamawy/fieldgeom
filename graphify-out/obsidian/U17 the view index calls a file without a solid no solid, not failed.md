---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Step 1 Commands and Report"
location: "L28"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# U17: the view index calls a file without a solid "no solid", not "failed"

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The "partly" and "failed" rows were not failed tests

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Decided by you
> | # | Decision |
> |---|---|
> | U17 | **The index of the views calls a file without a solid "no solid", not "failed", 2026-12-04.** You asked whether the many "partly" rows and the one "failed" meant failed tests. They did not. Your decision: change only that word, keep its colour, keep "loaded" and "partly" and everything else. "failed" remains for a file that cannot be read or a page that cannot be written |

Open in VS Code: [docs/DECISIONS.md:28](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:28)
<!-- context:end -->

## Connections
- [[Current state step 1 is done, stopped at GATE S1]] - `references` [EXTRACTED]
- [[Decisions made by the user (U1 to U17)]] - `references` [EXTRACTED]
- [[Views of the public files 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only)]] - `references` [INFERRED]
- [[index_page()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Step_1_Commands_and_Report