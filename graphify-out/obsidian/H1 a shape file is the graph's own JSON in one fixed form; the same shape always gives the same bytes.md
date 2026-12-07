---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 153"
location: "L168"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_153
---

# H1: a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F17 | **The test on real files reads at most 100 files of each top folder in the quick run, evenly spaced through the sorted names, and all of them with `FG_TEST_TIER=full`. A file where the two signs disagree gives one failure with its count** | A large public set (the BenchCAD edit set, 1,496 files) took 38 s in every run, and its first bad file hid two others behind the limit of ten failures. …

Open in VS Code: [docs/DECISIONS.md:168](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:168)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[to_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_153