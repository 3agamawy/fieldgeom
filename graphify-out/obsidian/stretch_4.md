---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 256"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_256
---

# stretch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:49)

```cpp
  bool identity = true;   // no transform above the leaf: the two frames are the same
  IAffine to_local;       // world -> the leaf's own frame
  Interval stretch{1.0};  // a world distance is an own-frame distance times a factor in here
```
<!-- context:end -->

## Connections
- [[Placement]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_256