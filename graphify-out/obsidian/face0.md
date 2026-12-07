---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 129"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_129
---

# face0

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:91](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:91)

```cpp
  Array<float> upper;      // the solid is at most this far from the centre
  Array<u32> block;        // where the entries of its eight children are, in eights
  Array<u32> face0, use0;  // where its lists start, with one more at the end
```
<!-- context:end -->

## Connections
- [[Level]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_129