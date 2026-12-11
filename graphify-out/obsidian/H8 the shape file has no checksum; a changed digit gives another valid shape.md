---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 294"
location: "L175"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_294
---

# H8: the shape file has no checksum; a changed digit gives another valid shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F17 | **The test on real files reads at most 100 files of each top folder in the quick run, evenly spaced through the sorted names, and all of them with `FG_TEST_TIER=full`. A file where the two signs disagree gives one failure with its count** | A large public set (the BenchCAD edit set, 1,496 files) took 38 s in every run, and its first bad file hid two others behind the limit of ten failures. …

Open in VS Code: [docs/DECISIONS.md:175](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:175)
<!-- context:end -->

## Connections
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_294