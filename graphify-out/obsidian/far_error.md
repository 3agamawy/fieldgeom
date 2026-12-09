---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 234"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# far_error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:31)

```cpp
  // Where the surface is far away a cell may have this error per mm of distance instead, if that is
  // more. Float32 cannot keep 0.001 mm at any distance. 0: it has to.
  double far_error = 0.0;
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_234