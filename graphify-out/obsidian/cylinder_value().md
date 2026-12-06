---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L60"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# cylinder_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernels.h]] · [include/fieldgeom/prim/kernels.h:60](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h:60)

```cpp
template <class S>
S cylinder_value(double r, double h, const S& x, const S& y, const S& z) {
  const S zero(0.0);
  const S dr = sqrt(sqr(x) + sqr(y)) - S(r);
  const S dz = abs(z) - S(h);
  return sqrt(sqr(max(dr, zero)) + sqr(max(dz, zero))) + min(max(dr, dz), zero);
}
```
<!-- context:end -->

## Connections
- [[kernels.h]] - `contains` [EXTRACTED]
- [[range()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry