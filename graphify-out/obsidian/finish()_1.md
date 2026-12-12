---
source_file: "src/brep/curvature.cpp"
type: "code"
community: "Community 56"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcurvature.cpp]] · [src/brep/curvature.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/curvature.cpp:31)

```cpp
// ka along da and kb along db, both for the normal n. Turned to the side of `out` and put in
// order.
SurfaceCurvature finish(double ka, const Vec3& da, double kb, const Vec3& db, const Vec3& n,
                        const Vec3& out, bool closed) {
  SurfaceCurvature c;
  c.found = true;
  c.closed_form = closed;
  const double side = dot(n, out) < 0.0 ? -1.0 : 1.0;
  ka *= side;
  kb *= side;
  c.normal = side * n;
  if (ka >= kb) {
    c.k1 = ka;
    c.d1 = da;
    c.k2 = kb;
    c.d2 = db;
  } else {
    c.k1 = kb;
    c.d1 = db;
    c.k2 = ka;
    c.d2 = da;
  }
  return c;
}
```
<!-- context:end -->

## Connections
- [[SurfaceCurvature]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepcurvature.cpp]] - `contains` [EXTRACTED]
- [[curvature()_1]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_56