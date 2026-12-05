---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Bounding Box Reach"
location: "L241"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Bounding_Box_Reach
---

# reach_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:241](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:241)

```cpp
Reach reach_of(const Model& m, const Solid& s, double chord_tolerance) {
  Reach out;
  std::vector<std::uint32_t> edges;
  for (const Shell& shell : s.shells) {
    for (std::uint32_t fi : shell.faces) {
      if (fi >= m.faces.size()) continue;
      const Face& face = m.faces[fi];
      const SurfaceKind kind = face.surface < m.surfaces.size() ? m.surfaces[face.surface].kind
                                                                : SurfaceKind::Unsupported;
      if (kind != SurfaceKind::Plane && kind != SurfaceKind::Cylinder &&
          kind != SurfaceKind::Cone) {
        ++out.faces_beyond_edges;
      }
      for (const Loop& loop : face.loops) {
        if (loop.coedges.empty() && loop.vertex < m.vertices.size()) {
          out.points.push_back(m.vertices[loop.vertex].point);
        }
        for (const CoEdge& ce : loop.coedges) {
          if (ce.edge < m.edges.size()) edges.push_back(ce.edge);
        }
      }
    }
  }
  // Each edge once, however many faces use it.
  std::sort(edges.begin(), edges.end());
  edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
  for (std::uint32_t ei : edges) {
    const Edge& e = m.edges[ei];
    if (e.v0 < m.vertices.size()) out.points.push_back(m.vertices[e.v0].point);
    if (e.v1 < m.vertices.size()) out.points.push_back(m.vertices[e.v1].point);
    const CurveKind kind =
        e.curve < m.curves.size() ? m.curves[e.curve].kind : CurveKind::Unsupported;
    const bool finite = std::isfinite(e.t0) && std::isfinite(e.t1);
    if (finite && (kind == CurveKind::Circle || kind == CurveKind::Ellipse)) {
      const Curve& c = m.curves[e.curve];
      out.arcs.push_back({c.frame, c.params[0],
                          kind == CurveKind::Circle ? c.params[0] : c.params[1], e.t0, e.t1});
    } else if (!edge_polyline(m, e, chord_tolerance, out.points)) {
      ++out.edges_not_measured;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Model]] - `references` [EXTRACTED]
- [[Reach]] - `references` [EXTRACTED]
- [[Solid_2]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `calls` [EXTRACTED]
- [[extent_of()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Bounding_Box_Reach