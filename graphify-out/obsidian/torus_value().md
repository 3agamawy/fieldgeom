---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L92"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# torus_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernels.h]] · [include/fieldgeom/prim/kernels.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h:92)

```cpp
template <class S>
S torus_value(double ring, double tube, const S& x, const S& y, const S& z) {
  return sqrt(sqr(sqrt(sqr(x) + sqr(y)) - S(ring)) + sqr(z)) - S(tube);
}
```
<!-- context:end -->

## Connections
- [[kernels.h]] - `contains` [EXTRACTED]
- [[range()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry