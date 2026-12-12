---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L175"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_225
---

# H8: the shape file has no checksum; a changed digit gives another valid shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |

Open in VS Code: [docs/DECISIONS.md:175](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:175)
<!-- context:end -->

## Connections
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_225