---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 147"
location: "L167"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_147
---

# H1: a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H1 | **A shape file is the graph's own JSON in one fixed form** (`include/fieldgeom/graph/shape.h`): version, units, root, parameters, then the nodes one per line by increasing id. Writing leaves out what is empty | The same shape always gives the same bytes, so two files compare as text and a change shows as changed lines. There is no second format | Medium: files exist once people save them. T …

Open in VS Code: [docs/DECISIONS.md:167](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:167)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[to_json()_1]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_147