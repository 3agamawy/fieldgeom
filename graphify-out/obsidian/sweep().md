---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# sweep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:89](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:89)

```cpp
// The angle an edge on a circle sweeps, radians.
double sweep(const brep::Model& m, const brep::Edge& e, const brep::Curve& c) {
  if (e.v0 == e.v1) return 2.0 * std::numbers::pi;
  const auto angle = [&](const Vec3& p) {
    const Vec3 d = p - c.frame.origin;
    return std::atan2(dot(d, c.frame.y), dot(d, c.frame.x));
  };
  double d = angle(m.vertices[e.v1].point) - angle(m.vertices[e.v0].point);
  if (!e.same_sense) d = -d;
  while (d <= 0.0) d += 2.0 * std::numbers::pi;
  return d;
}
```
<!-- context:end -->

## Connections
- [[Curve_16]] - `references` [EXTRACTED]
- [[Edge_15]] - `references` [EXTRACTED]
- [[Model_20]] - `references` [EXTRACTED]
- [[edge_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290