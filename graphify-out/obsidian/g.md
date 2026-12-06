---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 116"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# g

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:50)

```cpp
  IAffine to_local;       // world -> the leaf's own frame
  Interval stretch{1.0};  // a world distance is an own-frame distance times a factor in here
  double g = 1.0;         // transpose(M) * M = g * (I + E), M the matrix of to_local, and
```
<!-- context:end -->

## Connections
- [[Placement]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116