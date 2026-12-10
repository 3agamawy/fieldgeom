---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# stretched()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_test.cpp]] · [tests/fingerprint_test.cpp:155](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:155)

```cpp
// Moves everything that lies on one side of a plane: the part gets longer.
Model stretched(Model m, Vec3 way, double at, double by) {
  const auto move = [&](Vec3& p) { p = dot(p, way) > at ? p + by * way : p; };
  for (brep::Vertex& v : m.vertices) move(v.point);
  for (brep::Curve& c : m.curves) move(c.frame.origin);
  for (brep::Surface& s : m.surfaces) move(s.frame.origin);
  for (brep::BSplineCurve& b : m.splines) std::for_each(b.points.begin(), b.points.end(), move);
  return m;
}
```
<!-- context:end -->

## Connections
- [[Model_27]] - `references` [EXTRACTED]
- [[TEST()_25]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts