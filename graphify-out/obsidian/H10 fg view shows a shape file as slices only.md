---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 129"
location: "L177"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_129
---

# H10: fg view shows a shape file as slices only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H8 | **There is no checksum.** A changed digit gives another valid shape | The file is meant to be read, edited and compared by people. Measured: of 20,000 copies with one random damage, 19,645 were refused, 355 read as a whole shape, 211 of them a different one | Cheap to add later as an optional member |

Open in VS Code: [docs/DECISIONS.md:177](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:177)
<!-- context:end -->

## Connections
- [[A shape file has no edges to draw the slices then give the size of the view]] - `references` [INFERRED]
- [[view()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_129