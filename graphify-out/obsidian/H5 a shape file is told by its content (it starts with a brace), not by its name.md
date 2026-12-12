---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 212"
location: "L172"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_212
---

# H5: a shape file is told by its content (it starts with a brace), not by its name

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |

Open in VS Code: [docs/DECISIONS.md:172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:172)
<!-- context:end -->

## Connections
- [[Engineload()]] - `rationale_for` [INFERRED]
- [[looks_like_shape()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_212