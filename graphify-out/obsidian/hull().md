---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 151"
location: "L161"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_151
---

# hull()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:161](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:161)

```cpp
// The smallest interval that contains both.
constexpr Interval hull(const Interval& a, const Interval& b) {
  return {std::min(a.lo(), b.lo()), std::max(a.hi(), b.hi())};
}
```
<!-- context:end -->

## Connections
- [[dot-freeform()_1]] - `calls` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-hierarchies()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-lower()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [INFERRED]
- [[dot-world_box()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[apex_side()]] - `calls` [INFERRED]
- [[edge_box()]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [INFERRED]
- [[grow()]] - `calls` [INFERRED]
- [[interval.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_151