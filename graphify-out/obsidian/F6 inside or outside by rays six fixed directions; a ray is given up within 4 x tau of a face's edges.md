---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 17"
location: "L150"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_17
---

# F6: inside or outside by rays: six fixed directions; a ray is given up within 4 x tau of a face's edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |

Open in VS Code: [docs/DECISIONS.md:150](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:150)
<!-- context:end -->

## Connections
- [[A6 inside or outside by rays in a file with large gaps a known limit, not a question for the user]] - `references` [EXTRACTED]
- [[Two defects were found by the check on real files and fixed, each with a test of its own]] - `references` [EXTRACTED]
- [[by_rays()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_17