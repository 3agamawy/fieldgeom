---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# with_sign_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernels.h]] · [include/fieldgeom/prim/kernels.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h:27)

```cpp
// u with the sign of m: negative where m < 0, positive where m > 0. Where the sign of m is not
// known the interval version returns both possibilities.
inline double with_sign_of(double u, double m) { return m < 0.0 ? -u : u; }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[cone_value()]] - `calls` [EXTRACTED]
- [[kernels.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry