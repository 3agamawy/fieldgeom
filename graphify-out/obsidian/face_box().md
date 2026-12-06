---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 134"
location: "L142"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_134
---

# face_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:142](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:142)

```cpp
// A box that certainly contains the face. `geom`: the surface is one of the five kinds.
bool face_box(const Model& m, const Face& face, bool geom, const SurfaceGeom& g, Box3& out) {
  if (geom && (g.kind == SurfaceKind::Sphere || g.kind == SurfaceKind::Torus)) {
    out = box_of(g, 0.0, 0.0);
    return out.is_finite();
  }
  if (!geom && face.surface < m.surfaces.size() && m.surfaces[face.surface].boxed) {
    // A surface that is not evaluated, with the importer's box around all of it (a B-spline
    // surface: the box of its control points).
    out = m.surfaces[face.surface].box;
    return out.is_finite() && out.lo.x <= out.hi.x && out.lo.y <= out.hi.y && out.lo.z <= out.hi.z;
  }
  if (!geom || !face.complete) {
    return false;
  }
  bool any = false;
  Box3 edges{};
  const auto add = [&](const Box3& b) {
    edges = any ? hull(edges, b) : b;
    any = true;
  };
  for (const Loop& loop : face.loops) {
    for (const CoEdge& ce : loop.coedges) {
      Box3 b;
      if (ce.edge >= m.edges.size() || !edge_box(m, m.edges[ce.edge], b)) {
        return false;
      }
      add(b);
    }
    if (loop.coedges.empty() && loop.vertex < m.vertices.size()) {
      const Vec3 p = m.vertices[loop.vertex].point;
      add(Box3{p, p});
    }
  }
  if (!any || !edges.is_finite()) {
    return false;
  }
  if (g.kind == SurfaceKind::Plane) {
    out = edges;  // a bounded piece of a plane lies inside the hull of its boundary
    return true;
  }
  // Cylinder, cone: the band of the surface between the lowest and the highest boundary point.
  // A cone face that reaches its apex with no boundary there is completed by the caller.
  double z0 = kInf;
  double z1 = -kInf;
  for (int corner = 0; corner < 8; ++corner) {
    const Vec3 p{(corner & 1) != 0 ? edges.hi.x : edges.lo.x,
                 (corner & 2) != 0 ? edges.hi.y : edges.lo.y,
                 (corner & 4) != 0 ? edges.hi.z : edges.lo.z};
    const Interval h = dot(IVec3(p) - IVec3(g.frame.origin), IVec3(g.frame.z));
    z0 = std::min(z0, h.lo());
    z1 = std::max(z1, h.hi());
  }
  out = box_of(g, z0, z1);
  return out.is_finite();
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Face]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[box_of()_1]] - `calls` [INFERRED]
- [[edge_box()]] - `calls` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_134