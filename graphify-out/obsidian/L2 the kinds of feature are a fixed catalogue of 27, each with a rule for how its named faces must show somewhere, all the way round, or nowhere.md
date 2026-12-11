---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L184"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L2: the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show: somewhere, all the way round, or nowhere

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H1 | **A shape file is the graph's own JSON in one fixed form** (`include/fieldgeom/graph/shape.h`): version, units, root, parameters, then the nodes one per line by increasing id. Writing leaves out what is empty | The same shape always gives the same bytes, so two files compare as text and a change shows as changed lines. There is no second format | Medium: files exist once people save them. T …

Open in VS Code: [docs/DECISIONS.md:184](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:184)
<!-- context:end -->

## Connections
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31