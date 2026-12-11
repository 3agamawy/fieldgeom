---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 259"
location: "L265"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# pointers_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:265](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:265)

```cpp
OwnVectors pointers_of(const Model& m, const std::vector<char>& seam) {
  OwnVectors o;
  std::vector<Vec3> points;
  double radius = 0.0;
  std::vector<char> edge_seen(m.edges.size(), 0);
  std::vector<char> vertex_seen(m.vertices.size(), 0);
  const auto add_edge = [&](const Edge& e) {
    if (e.v0 != e.v1) {
      for (const std::uint32_t v : {e.v0, e.v1}) {
        if (v >= m.vertices.size() || vertex_seen[v] != 0) continue;
        vertex_seen[v] = 1;
        points.push_back(m.vertices[v].point);
      }
      return;
    }
    if (e.curve >= m.curves.size() || !has_data(m, m.curves[e.curve])) return;
    const Curve& k = m.curves[e.curve];
    if (is_conic(k.kind)) {
      points.push_back(k.frame.origin);
      radius = std::max(radius, k.params[0]);
      return;
    }
    const std::vector<Vec3>& p = m.splines[k.spline].points;
    Vec3 sum{};
    for (const Vec3& q : p) sum = sum + q;
    points.push_back(sum / static_cast<double>(p.size()));
    for (const Vec3& q : p) radius = std::max(radius, norm(q - points.back()));
  };
  for (const Face& f : m.faces) {
    if (f.surface < m.surfaces.size()) {
      const Surface& s = m.surfaces[f.surface];
      switch (s.kind) {
        case SurfaceKind::Plane:
          o.pointers.push_back({1, (f.same_sense ? 1.0 : -1.0) * s.frame.z});
          break;
        case SurfaceKind::Cone:
          o.pointers.push_back({2, s.frame.z});
          break;
        case SurfaceKind::Cylinder:
        case SurfaceKind::Torus:
          o.pointers.push_back({3, s.frame.z});
          o.pointers.push_back({3, -s.frame.z});
          radius = std::max(radius, s.params[0] + s.params[1]);
          break;
        case SurfaceKind::Sphere:
          radius = std::max(radius, s.params[0]);
          break;
        case SurfaceKind::Revolution:
        case SurfaceKind::Extrusion:
          if (is_freeform(m, s)) {
            const int tag = s.kind == SurfaceKind::Revolution ? 4 : 5;
            o.pointers.push_back({tag, (f.same_sense ? 1.0 : -1.0) * s.frame.z});
          }
          break;
        case SurfaceKind::BSpline:
          if (is_freeform(m, s) && !m.spline_surfaces[s.spline].points.empty()) {
            const std::vector<Vec3>& p = m.spline_surfaces[s.spline].points;
            Vec3 sum{};
            for (const Vec3& q : p) sum = sum + q;
            points.push_back(sum / static_cast<double>(p.size()));
            for (const Vec3& q : p) radius = std::max(radius, norm(q - points.back()));
          }
          break;
        default:
          break;
      }
      if (s.kind == SurfaceKind::Sphere || s.kind == SurfaceKind::Torus) {
        points.push_back(s.frame.origin);
      }
      // Only what moves with the shape: the frame of a B-spline surface is no part of it, and
      // a swept surface has only its z.
      if (s.kind == SurfaceKind::Revolution || s.kind == SurfaceKind::Extrusion) {
        o.spare.push_back(s.frame.z);
      } else if (s.kind != SurfaceKind::BSpline) {
        for (const Vec3 v : {s.frame.z, s.frame.x, s.frame.y}) o.spare.push_back(v);
      }
    }
    for (const Loop& l : f.loops) {
      for (const CoEdge& c : l.coedges) {
        if (c.edge >= m.edges.size() || edge_seen[c.edge] != 0 || seam[c.edge] != 0) continue;
```
*… 8 more lines: [src/brep/fingerprint.cpp:265-352](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:265)*
<!-- context:end -->

## Connections
- [[Model_19]] - `references` [EXTRACTED]
- [[OwnVectors]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_2]] - `calls` [EXTRACTED]
- [[has_data()]] - `calls` [EXTRACTED]
- [[is_conic()]] - `calls` [INFERRED]
- [[is_freeform()]] - `calls` [INFERRED]
- [[set_origin()]] - `calls` [INFERRED]
- [[vector_91]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259