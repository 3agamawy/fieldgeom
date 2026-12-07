---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# chunks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:70)

```cpp
// How many chunks a list of n takes.
FG_HD u32 chunks(u32 n) { return (n + kChunk - 1) / kChunk; }
```
<!-- context:end -->

## Connections
- [[FG_HD_3]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[grow()_3]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95