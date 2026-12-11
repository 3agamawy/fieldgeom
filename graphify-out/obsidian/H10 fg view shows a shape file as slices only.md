---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 143"
location: "L177"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_143
---

# H10: fg view shows a shape file as slices only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F17 | **The test on real files reads at most 100 files of each top folder in the quick run, evenly spaced through the sorted names, and all of them with `FG_TEST_TIER=full`. A file where the two signs disagree gives one failure with its count** | A large public set (the BenchCAD edit set, 1,496 files) took 38 s in every run, and its first bad file hid two others behind the limit of ten failures. …

Open in VS Code: [docs/DECISIONS.md:177](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:177)
<!-- context:end -->

## Connections
- [[A shape file has no edges to draw the slices then give the size of the view]] - `references` [INFERRED]
- [[view()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_143