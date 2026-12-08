---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 116"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:16](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:16)

```cpp
inline Vec3 place(const Control& c) { return {c.x / c.w, c.y / c.w, c.z / c.w}; }
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[longer()]] - `calls` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116