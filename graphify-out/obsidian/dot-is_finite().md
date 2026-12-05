---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 27"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .is_finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Box3::is_finite` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:30)

```cpp
  constexpr bool is_finite() const {
    const double inf = std::numeric_limits<double>::infinity();
    return lo.x > -inf && lo.y > -inf && lo.z > -inf && hi.x < inf && hi.y < inf && hi.z < inf;
  }
```
<!-- context:end -->

## Connections
- [[dot-primitive()]] - `calls` [INFERRED]
- [[Box3]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27