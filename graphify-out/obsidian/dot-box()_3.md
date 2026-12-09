---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 141"
location: "L52"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_141
---

# .box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IVec3::box` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:52)

```cpp
  constexpr Box3 box() const { return {{x.lo(), y.lo(), z.lo()}, {x.hi(), y.hi(), z.hi()}}; }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[IVec3]] - `method` [EXTRACTED]
- [[add_box()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[stretch_box()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_141