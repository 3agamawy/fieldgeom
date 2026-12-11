---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 280"
location: "L177"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_280
---

# H10: fg view shows a shape file as slices only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H1 | **A shape file is the graph's own JSON in one fixed form** (`include/fieldgeom/graph/shape.h`): version, units, root, parameters, then the nodes one per line by increasing id. Writing leaves out what is empty | The same shape always gives the same bytes, so two files compare as text and a change shows as changed lines. There is no second format | Medium: files exist once people save them. T …

Open in VS Code: [docs/DECISIONS.md:177](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:177)
<!-- context:end -->

## Connections
- [[A shape file has no edges to draw the slices then give the size of the view]] - `references` [INFERRED]
- [[view()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_280