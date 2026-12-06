---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L68"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# capsule_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernels.h]] · [include/fieldgeom/prim/kernels.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h:68)

```cpp
template <class S>
S capsule_value(double r, double h, const S& x, const S& y, const S& z) {
  return sqrt(sqr(x) + sqr(y) + sqr(max(abs(z) - S(h), S(0.0)))) - S(r);
}
```
<!-- context:end -->

## Connections
- [[kernels.h]] - `contains` [EXTRACTED]
- [[range()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry