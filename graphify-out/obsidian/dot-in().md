---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 30"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# .in()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Numbers::in` · in [[cut_support.h]] · [tests/cut_support.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:30)

```cpp
  Vec3 in(const Vec3& lo, const Vec3& hi) {
    const double x = between(lo.x, hi.x);
    const double y = between(lo.y, hi.y);
    return {x, y, between(lo.z, hi.z)};
  }
```
<!-- context:end -->

## Connections
- [[dot-between()_1]] - `calls` [EXTRACTED]
- [[Numbers]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30