---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 133"
location: "L159"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_133
---

# F15: the test on real files prints one line per folder under samples/, never a line per file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F14 | **Determinism is checked against stored digests** (`tests/data/determinism/field.txt`): one per test model, written by one compiler and checked by both. `FG_UPDATE_DIGESTS=1` stores them again after a deliberate change | P2 criterion 20. Any change of a single bit of a result shows up as a failed test | Cheap |

Open in VS Code: [docs/DECISIONS.md:169](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:169)
<!-- context:end -->

## Connections
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_133