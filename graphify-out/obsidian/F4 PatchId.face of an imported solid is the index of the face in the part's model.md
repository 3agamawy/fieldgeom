---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 212"
location: "L148"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_212
---

# F4: PatchId.face of an imported solid is the index of the face in the part's model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |

Open in VS Code: [docs/DECISIONS.md:148](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:148)
<!-- context:end -->

## Connections
- [[PatchInfo]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_212