---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 110"
location: "L148"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_110
---

# F5: a cone face that holds its apex with no vertex or edge there reaches the apex

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F5 | **A cone face that holds its apex with no vertex or edge there reaches the apex: its box takes the apex in, and so does the box `fg inspect` reports** | Found by the check against real files. Before, such a cone was answered wrongly and certified | Cheap |

Open in VS Code: [docs/DECISIONS.md:148](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:148)
<!-- context:end -->

## Connections
- [[Builder]] - `rationale_for` [INFERRED]
- [[Two defects were found by the check on real files and fixed, each with a test of its own]] - `references` [EXTRACTED]
- [[holds_apex()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_110