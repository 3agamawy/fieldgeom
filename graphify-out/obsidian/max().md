---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L172"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# max()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:172](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:172)

```cpp
constexpr Interval max(const Interval& a, const Interval& b) {
  return {std::max(a.lo(), b.lo()), std::max(a.hi(), b.hi())};
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry