---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# hull()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:176](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:176)

```cpp
// The smallest interval that contains both.
constexpr Interval hull(const Interval& a, const Interval& b) {
  return {std::min(a.lo(), b.lo()), std::max(a.hi(), b.hi())};
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry