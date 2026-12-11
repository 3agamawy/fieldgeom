---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# surface_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:136)

```cpp
std::string surface_text(const Model& m, const Face& f) {
  if (f.surface >= m.surfaces.size()) return "? no surface";
  const Surface& s = m.surfaces[f.surface];
  const double sense = f.same_sense ? 1.0 : -1.0;
  const std::string sign = f.same_sense ? "+ " : "- ";
  const std::string o = " o=" + place(s.frame.origin);
  const std::string axis = o + " z=" + way(s.frame.z);
  switch (s.kind) {
    case SurfaceKind::Plane:
      return "+ plane n=" + way(sense * s.frame.z) +
             " d=" + mm(sense * dot(s.frame.origin, s.frame.z));
    case SurfaceKind::Cylinder:
      return sign + "cylinder" + axis + " r=" + mm(s.params[0]);
    case SurfaceKind::Cone:
      return sign + "cone" + axis + " r=" + mm(s.params[0]) +
             " angle=" + fine(s.params[1] * kDegrees);
    case SurfaceKind::Sphere:
      return sign + "sphere" + o + " r=" + mm(s.params[0]);
    case SurfaceKind::Torus:
      return sign + "torus" + axis + " R=" + mm(s.params[0]) + " r=" + mm(s.params[1]);
    default:
      break;
  }
  if (!is_freeform(m, s)) return std::string("? ") + to_string(s.kind);
  if (s.kind == SurfaceKind::Revolution) {
    return sign + "revolution" + axis + " curve=" + swept_text(m, m.curves[s.curve]);
  }
  if (s.kind == SurfaceKind::Extrusion) {
    return sign + "extrusion z=" + way(s.frame.z) + " curve=" + swept_text(m, m.curves[s.curve]);
  }
  const BSplineSurface& b = m.spline_surfaces[s.spline];
  return sign + "bspline degrees=(" + std::to_string(b.degree_u) + ", " +
         std::to_string(b.degree_v) + ") rows=" + std::to_string(b.rows) +
         " knots_u=" + plain(b.knots_u) + " knots_v=" + plain(b.knots_v) +
         (b.weights.empty() ? "" : " weights=" + plain(b.weights)) +
         " points=" + points_text(b.points);
}
```
<!-- context:end -->

## Connections
- [[Face_14]] - `references` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[equation_text()]] - `calls` [EXTRACTED]
- [[fine()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[is_freeform()]] - `calls` [INFERRED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[place()_1]] - `calls` [EXTRACTED]
- [[plain()_1]] - `calls` [EXTRACTED]
- [[points_text()]] - `calls` [EXTRACTED]
- [[string_66]] - `references` [EXTRACTED]
- [[swept_text()]] - `calls` [EXTRACTED]
- [[to_string()_5]] - `calls` [INFERRED]
- [[way()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243