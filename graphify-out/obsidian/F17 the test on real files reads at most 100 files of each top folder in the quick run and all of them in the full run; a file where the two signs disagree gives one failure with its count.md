---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 104"
location: "L161"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_104
---

# F17: the test on real files reads at most 100 files of each top folder in the quick run and all of them in the full run; a file where the two signs disagree gives one failure with its count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F16 | **The Python bindings (P2 criterion 19) are not built in step 2** | `COST_PLAN.md`, "Slimmed P2". They wait until you say go | Cheap |

Open in VS Code: [docs/DECISIONS.md:161](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:161)
<!-- context:end -->

## Connections
- [[A7 a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified a known gap, found in three files of the BenchCAD edit set]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_104