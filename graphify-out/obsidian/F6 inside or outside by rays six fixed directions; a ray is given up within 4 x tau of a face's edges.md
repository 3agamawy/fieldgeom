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

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F5 | **A cone face that holds its apex with no vertex or edge there reaches the apex: its box takes the apex in, and so does the box `fg inspect` reports** | Found by the check against real files. Before, such a cone was answered wrongly and certified | Cheap |

Open in VS Code: [docs/DECISIONS.md:150](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:150)
<!-- context:end -->

## Connections
- [[A6 inside or outside by rays in a file with large gaps a known limit, not a question for the user]] - `references` [EXTRACTED]
- [[Two defects were found by the check on real files and fixed, each with a test of its own]] - `references` [EXTRACTED]
- [[by_rays()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_17