---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 111"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# .contains()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Box3::contains` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:27)

```cpp
  constexpr bool contains(Vec3 p) const {
    return lo.x <= p.x && p.x <= hi.x && lo.y <= p.y && p.y <= hi.y && lo.z <= p.z && p.z <= hi.z;
  }
```
<!-- context:end -->

## Connections
- [[Box3]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111