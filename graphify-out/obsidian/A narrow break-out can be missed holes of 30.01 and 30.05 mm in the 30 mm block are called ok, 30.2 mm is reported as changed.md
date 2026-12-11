---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 225"
location: "L295"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_225
---

# A narrow break-out can be missed: holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2c: the feature layer › Weaker than asked, and not built
> - **A narrow break-out can be missed.** The state is worked out by sampling, and an opening is
>   seen only when a whole 5 degree sector of the wall shows nothing. Measured on the 30 mm block: a
>   hole of 30.2 mm is reported as changed, and holes of 30.01 and 30.05 mm, which do break out, are
>   **called ok**. The 35 mm hole of the criterion is far above this limit. Ranges of the field over
>   each sector would close it (`DECISIONS.md`, L4).

Open in VS Code: [docs/reports/P2.md:295](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:295)
<!-- context:end -->

## Connections
- [[L4 a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed]] - `references` [EXTRACTED]
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - `references` [EXTRACTED]
- [[feature_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_225