---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L158"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_225
---

# F14: determinism is checked against stored digests, written by one compiler and checked by both

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R2 | **A part is one group of representations that describe the same shape.** Placements come from the relationship between two representations or from a mapped item, whichever the file uses | Both assembly mechanisms give the same tree. Tested on generated files of both kinds | Moderate |

Open in VS Code: [docs/DECISIONS.md:158](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:158)
<!-- context:end -->

## Connections
- [[determinism_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_225