---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 125"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_125
---

# back

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:51)

```cpp
  Interval stretch{1.0};  // a world distance is an own-frame distance times a factor in here
  double g = 1.0;         // transpose(M) * M = g * (I + E), M the matrix of to_local, and
  double back = 0.0;      // the norm of E * inverse(I + E) is at most this
```
<!-- context:end -->

## Connections
- [[Placement]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_125