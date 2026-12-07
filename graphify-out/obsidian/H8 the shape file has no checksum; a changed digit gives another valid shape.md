---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 48"
location: "L175"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_48
---

# H8: the shape file has no checksum; a changed digit gives another valid shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H1 | **A shape file is the graph's own JSON in one fixed form** (`include/fieldgeom/graph/shape.h`): version, units, root, parameters, then the nodes one per line by increasing id. Writing leaves out what is empty | The same shape always gives the same bytes, so two files compare as text and a change shows as changed lines. There is no second format | Medium: files exist once people save them. T …

Open in VS Code: [docs/DECISIONS.md:175](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:175)
<!-- context:end -->

## Connections
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_48