---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 6"
location: "L204"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_6
---

# E2: a hyperbola is one rational piece of degree 2 in s = tanh(u / 2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | H1 | **A shape file is the graph's own JSON in one fixed form** (`include/fieldgeom/graph/shape.h`): version, units, root, parameters, then the nodes one per line by increasing id. Writing leaves out what is empty | The same shape always gives the same bytes, so two files compare as text and a change shows as changed lines. There is no second format | Medium: files exist once people save them. T …

Open in VS Code: [docs/DECISIONS.md:204](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:204)
<!-- context:end -->

## Connections
- [[N5 kernels use only correctly rounded operations]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_6