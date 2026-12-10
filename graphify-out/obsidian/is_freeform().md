---
source_file: "src/brep/model.cpp"
type: "code"
community: "Community 270"
location: "L49"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_270
---

# is_freeform()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.cpp]] · [src/brep/model.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/model.cpp:49)

```cpp
bool is_freeform(const Model& m, const Surface& s) noexcept {
  constexpr std::uint32_t most = kMaxSurfaceDegree;
  if (s.kind == SurfaceKind::BSpline) {
    if (s.spline >= m.spline_surfaces.size()) return false;
    const BSplineSurface& b = m.spline_surfaces[s.spline];
    return b.degree_u >= 1 && b.degree_u <= most && b.degree_v >= 1 && b.degree_v <= most;
  }
  if (s.kind != SurfaceKind::Revolution && s.kind != SurfaceKind::Extrusion) return false;
  if (s.curve >= m.curves.size()) return false;
  const Curve& c = m.curves[s.curve];
  if (is_exact(c.kind)) return true;
  if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return false;
  const std::uint32_t degree = m.splines[c.spline].degree;
  return degree >= 1 && degree <= most;
}
```
<!-- context:end -->

## Connections
- [[dot-surface()_3]] - `calls` [INFERRED]
- [[dot-surface()_4]] - `calls` [INFERRED]
- [[Model_20]] - `references` [EXTRACTED]
- [[Surface_17]] - `references` [EXTRACTED]
- [[brepmodel.cpp]] - `contains` [EXTRACTED]
- [[check()]] - `calls` [INFERRED]
- [[is_exact()]] - `calls` [EXTRACTED]
- [[pointers_of()]] - `calls` [INFERRED]
- [[surface_text()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_270