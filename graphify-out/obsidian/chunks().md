---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# chunks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:71)

```cpp
// How many chunks a list of n takes.
FG_HD u32 chunks(u32 n) { return (n + kChunk - 1) / kChunk; }
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[grow()_2]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39