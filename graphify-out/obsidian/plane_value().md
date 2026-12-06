---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L39"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# plane_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernels.h]] · [include/fieldgeom/prim/kernels.h:39](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h:39)

```cpp
template <class S>
S plane_value(double nx, double ny, double nz, double d, const S& x, const S& y, const S& z) {
  const S len = sqrt(sqr(S(nx)) + sqr(S(ny)) + sqr(S(nz)));
  return (S(nx) * x + S(ny) * y + S(nz) * z - S(d)) / len;
}
```
<!-- context:end -->

## Connections
- [[kernels.h]] - `contains` [EXTRACTED]
- [[range()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry