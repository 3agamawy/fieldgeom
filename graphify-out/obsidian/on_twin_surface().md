---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 169"
location: "L263"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# on_twin_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:263](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:263)

```cpp
// Is the plain field of the twin on both sides of zero next to q? Then q is on the solid's
// surface. This is the slow test for sphere and torus faces.
inline bool on_twin_surface(const Twin& t, Vec3 q, Vec3 normal, double step = 1e-6) {
  const double a = plain_field(t.g, t.root, q - step * normal);
  const double b = plain_field(t.g, t.root, q + step * normal);
  return (a < 0.0) != (b < 0.0);
}
```
<!-- context:end -->

## Connections
- [[TEST()_16]] - `calls` [INFERRED]
- [[TEST()_28]] - `calls` [INFERRED]
- [[Twin]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[face_cloud()]] - `calls` [EXTRACTED]
- [[plain_field()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_169