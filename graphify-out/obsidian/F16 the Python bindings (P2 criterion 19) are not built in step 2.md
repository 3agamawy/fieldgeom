---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 26"
location: "L160"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_26
---

# F16: the Python bindings (P2 criterion 19) are not built in step 2

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F14 | **Determinism is checked against stored digests** (`tests/data/determinism/field.txt`): one per test model, written by one compiler and checked by both. `FG_UPDATE_DIGESTS=1` stores them again after a deliberate change | P2 criterion 20. Any change of a single bit of a result shows up as a failed test | Cheap |

Open in VS Code: [docs/DECISIONS.md:160](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:160)
<!-- context:end -->

## Connections
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_26