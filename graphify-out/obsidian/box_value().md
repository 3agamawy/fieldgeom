---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L50"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# box_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernels.h]] · [include/fieldgeom/prim/kernels.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h:50)

```cpp
template <class S>
S box_value(double hx, double hy, double hz, const S& x, const S& y, const S& z) {
  const S zero(0.0);
  const S qx = abs(x) - S(hx);
  const S qy = abs(y) - S(hy);
  const S qz = abs(z) - S(hz);
  return sqrt(sqr(max(qx, zero)) + sqr(max(qy, zero)) + sqr(max(qz, zero))) +
         min(max(qx, max(qy, qz)), zero);
}
```
<!-- context:end -->

## Connections
- [[kernels.h]] - `contains` [EXTRACTED]
- [[range()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry