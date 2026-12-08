---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 38"
location: "L48"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_38
---

# to_local

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:48)

```cpp
  bool identity = true;   // no transform above the leaf: the two frames are the same
  IAffine to_local;       // world -> the leaf's own frame
```
<!-- context:end -->

## Connections
- [[Placement]] - `defines` [EXTRACTED]
- [[meet()_1]] - `calls` [INFERRED]
- [[normal()]] - `calls` [INFERRED]
- [[outline()_1]] - `calls` [INFERRED]
- [[pipe_and_bend()]] - `calls` [INFERRED]
- [[roundness()]] - `calls` [INFERRED]
- [[same()]] - `calls` [INFERRED]
- [[value()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_38