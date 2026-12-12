---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L324"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# seams_elsewhere()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:324](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:324)

```cpp
// The solid with the seam of every round face and of every circle elsewhere: each cylinder, cone
// and torus is counted from another angle about its axis, each sphere from another pole, each
// circle from another point, and each ellipse from its other end. No point of the solid moves.
brep::Model seams_elsewhere(brep::Model m, std::mt19937_64& rng, std::size_t& turned) {
  for (brep::Surface& s : m.surfaces) {
    if (s.kind == brep::SurfaceKind::Sphere) {
      Frame3 f = any_place(rng, 0.0);
      f.origin = s.frame.origin;
      s.frame = f;
    } else if (s.kind == brep::SurfaceKind::Cylinder || s.kind == brep::SurfaceKind::Cone ||
               s.kind == brep::SurfaceKind::Torus) {
      s.frame = turned_about_own_z(s.frame, kTurnPi * any(rng));
    } else {
      continue;
    }
    ++turned;
  }
  std::vector<bool> refitted(m.curves.size(), false);
  for (std::size_t i = 0; i < m.curves.size(); ++i) {
    brep::Curve& c = m.curves[i];
    if (c.kind == brep::CurveKind::Circle) {
      c.frame = turned_about_own_z(c.frame, kTurnPi * any(rng));
    } else if (c.kind == brep::CurveKind::Ellipse) {
      c.frame = {c.frame.origin, -1.0 * c.frame.x, -1.0 * c.frame.y, c.frame.z};
    } else {
      continue;
    }
    refitted[i] = true;
    ++turned;
  }
  for (brep::Edge& e : m.edges) {
    if (e.curve < refitted.size() && refitted[e.curve]) refit(m, e);
  }
  return m;
}
```
<!-- context:end -->

## Connections
- [[Model_25]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[any_place()_3]] - `calls` [EXTRACTED]
- [[mt19937_64_9]] - `references` [EXTRACTED]
- [[refit()]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_42]] - `references` [EXTRACTED]
- [[turned_about_own_z()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279