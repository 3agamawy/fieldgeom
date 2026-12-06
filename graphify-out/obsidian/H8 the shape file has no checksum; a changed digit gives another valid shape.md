---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 116"
location: "L175"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_116
---

# H8: the shape file has no checksum; a changed digit gives another valid shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H8 | **There is no checksum.** A changed digit gives another valid shape | The file is meant to be read, edited and compared by people. Measured: of 20,000 copies with one random damage, 19,645 were refused, 355 read as a whole shape, 211 of them a different one | Cheap to add later as an optional member |

Open in VS Code: [docs/DECISIONS.md:175](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:175)
<!-- context:end -->

## Connections
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_116