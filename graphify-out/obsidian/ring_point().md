---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 320"
location: "L452"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# ring_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:452](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:452)

```cpp
// The rings are at 0.7, 2.3 and 4.1 radians of the turn about the tube: places where no part is
// likely to have an edge along the ring.
Vec3 ring_point(const SurfaceGeom& g, const Vec3& p, int ring, int sixths) {
  const Vec3 l = to_local(g.frame, p);
  const double rho = std::sqrt(l.x * l.x + l.y * l.y);
  if (!(rho > 0.0)) {
    return p;
  }
  double c = l.x / rho;
  double s = l.y / rho;
  const double half = sixths > 0 ? 0.8660254037844386 : -0.8660254037844386;
  for (int i = sixths > 0 ? sixths : -sixths; i > 0; --i) {
    const double turned = 0.5 * c - half * s;
    s = half * c + 0.5 * s;
    c = turned;
  }
  const double reach = g.big + g.r * kTurn[ring][0];
  return to_world(g.frame, Vec3{reach * c, reach * s, g.r * kTurn[ring][1]});
}
```
<!-- context:end -->

## Connections
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]
- [[to_local_1]] - `calls` [INFERRED]
- [[to_world()_1]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320