---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# face_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:195](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:195)

```cpp
// A box that certainly contains the face. `geom`: the surface is one of the five kinds.
// `edge_of`: the prepared edge of every model edge that a face of the solid uses, and `edge_why`
// whether it could be prepared. A plane, a cylinder or a cone gets the box of its edges, as the
// edges run between their ends and not all along their curves: on these surfaces the normal stays
// the same along each straight line, so a face reaches no farther than its boundary does, except
// to the apex of a cone, which the caller adds. A sphere and a torus get the box of the whole
// surface.
bool face_box(const Model& m, const FaceSet::Data& d, const std::vector<std::uint32_t>& edge_of,
              const std::vector<const char*>& edge_why, const Face& face, bool geom,
              const SurfaceGeom& g, Box3& out) {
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
      if (ce.edge >= m.edges.size()) {
        return false;
      }
      const std::uint32_t prepared = edge_of[ce.edge];
      if (prepared != kNoIndex && edge_why[prepared] == nullptr) {
        // The stretch the edge covers, not its whole curve: an edge on a long ellipse is short.
        const PEdge& pe = d.edges[prepared];
        b = pe.pieces != kNoIndex ? d.curves[pe.pieces].box : stretch_box(pe.st);
        const Vec3 v0 = d.vertices[pe.v0].point;
        const Vec3 v1 = d.vertices[pe.v1].point;
        b = hull(b, hull(Box3{v0, v0}, Box3{v1, v1}));
        if (!b.is_finite()) {
          return false;
        }
      } else if (!edge_box(m, m.edges[ce.edge], nullptr, b)) {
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
  out = edges;
  if (g.kind == SurfaceKind::Plane) {
    return true;
  }
  // A cylinder or a cone also lies inside the band of its surface between the lowest and the
  // highest boundary point, which is the smaller box where an edge is known only by the box of its
  // control points. A cone face that reaches its apex with no boundary there is completed by the
  // caller.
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
  const Box3 band = box_of(g, z0, z1);
  if (band.is_finite()) {
    out = {{std::max(out.lo.x, band.lo.x), std::max(out.lo.y, band.lo.y),
```
*… 6 more lines: [src/brep/face_set_build.cpp:188-273](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:188)*
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Face_7]] - `references` [EXTRACTED]
- [[Model_7]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[box_of()]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[edge_box()]] - `calls` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[stretch_box()]] - `calls` [INFERRED]
- [[uint32_t_22]] - `references` [EXTRACTED]
- [[vector_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151