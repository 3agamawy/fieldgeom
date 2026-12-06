---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "B-rep Topology Types"
location: "L160"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# F17: the test on real files reads at most 100 files of each top folder in the quick run and all of them in the full run; a file where the two signs disagree gives one failure with its count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F17 | **The test on real files reads at most 100 files of each top folder in the quick run, evenly spaced through the sorted names, and all of them with `FG_TEST_TIER=full`. A file where the two signs disagree gives one failure with its count** | A large public set (the BenchCAD edit set, 1,496 files) took 38 s in every run, and its first bad file hid two others behind the limit of ten failures. …

Open in VS Code: [docs/DECISIONS.md:160](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:160)
<!-- context:end -->

## Connections
- [[A7 a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified a known gap, found in three files of the BenchCAD edit set]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/B-rep_Topology_Types