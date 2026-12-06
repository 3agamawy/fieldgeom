---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# abs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:160](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:160)

```cpp
constexpr Interval abs(const Interval& a) {
  if (a.lo() >= 0.0) {
    return a;
  }
  if (a.hi() <= 0.0) {
    return -a;
  }
  return {0.0, std::max(-a.lo(), a.hi())};
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry