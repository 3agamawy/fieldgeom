---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Fixture Solid Builders"
location: "L85"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# clamp()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:85](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:85)

```cpp
// The interval with both ends moved into [lo, hi]. Exact.
constexpr Interval clamp(const Interval& a, double lo, double hi) {
  return max(min(a, Interval(hi)), Interval(lo));
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[box_foot()]] - `calls` [INFERRED]
- [[capsule_foot()]] - `calls` [INFERRED]
- [[cone_foot()]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cylinder_foot()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[nearest_on_line()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders