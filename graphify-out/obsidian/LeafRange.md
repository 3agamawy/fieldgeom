---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 361"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_361
---

# LeafRange

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::LeafRange` · in [[program.h]] · [include/fieldgeom/compile/program.h:121](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:121)

```cpp
// The same promises for every point of a box.
struct LeafRange {
  Interval value;
  bool lower_ok = true;
  bool upper_ok = true;
};
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[leaf_range()]] - `references` [EXTRACTED]
- [[lower_ok_2]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[upper_ok_2]] - `defines` [EXTRACTED]
- [[value_10]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_361