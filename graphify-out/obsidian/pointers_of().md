---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L192"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# pointers_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:192](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:192)

```cpp
Own pointers_of(const Model& m, const std::vector<char>& seam) {
  Own o;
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
        default:
          break;
      }
      if (s.kind == SurfaceKind::Sphere || s.kind == SurfaceKind::Torus) {
        points.push_back(s.frame.origin);
      }
      for (const Vec3 v : {s.frame.z, s.frame.x, s.frame.y}) o.spare.push_back(v);
    }
    for (const Loop& l : f.loops) {
      for (const CoEdge& c : l.coedges) {
        if (c.edge >= m.edges.size() || edge_seen[c.edge] != 0 || seam[c.edge] != 0) continue;
        edge_seen[c.edge] = 1;
        add_edge(m.edges[c.edge]);
      }
    }
  }
  for (const Vec3& p : points) o.origin = o.origin + p / static_cast<double>(points.size());
  o.reach = radius;
  for (const Vec3& p : points) o.reach = std::max(o.reach, norm(p - o.origin));
  if (!(o.reach > 0.0)) o.reach = 1.0;
  for (Pointer& p : o.pointers) p.v = o.reach * p.v;
  for (const Vec3& p : points) o.pointers.push_back({0, p - o.origin});
  return o;
}
```
<!-- context:end -->

## Connections
- [[Model_18]] - `references` [EXTRACTED]
- [[Own]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[has_data()]] - `calls` [EXTRACTED]
- [[is_conic()]] - `calls` [INFERRED]
- [[vector_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41