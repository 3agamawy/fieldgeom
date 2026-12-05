---
source_file: "apps/fg/view.cpp"
type: "code"
community: "View Page Builder"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# view_model_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.cpp]] · [apps/fg/view.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.cpp:44)

```cpp
std::string view_model_json(const io::ImportResult& r, const io::ModelExtent& extent,
                            ViewStats& stats) {
  stats = {};
  // Fine enough for a screen: a four-thousandth of the model's size.
  const double size = extent.total.valid ? norm(extent.total.max - extent.total.min) : 0.0;
  stats.chord_tolerance = size > 0.0 ? size / 4000.0 : 0.01;

  JsonWriter j;
  j.begin_object();
  j.key("view_version").integer(1);
  j.key("chord_tolerance_mm").number(stats.chord_tolerance);
  j.key("parts").begin_array();
  std::vector<Vec3> points;
  for (const io::Part& part : r.parts) {
    const brep::Model& m = part.model;
    j.begin_object();
    j.key("name").text(part.name);
    j.key("faces").begin_array();
    for (const brep::Face& f : m.faces) {
      const brep::SurfaceKind kind = f.surface < m.surfaces.size() ? m.surfaces[f.surface].kind
                                                                   : brep::SurfaceKind::Unsupported;
      j.begin_array(true).count(f.source.entity_id).text(brep::to_string(kind)).end_array();
    }
    j.end_array();
    // The faces that use each edge.
    std::vector<std::vector<std::uint32_t>> faces_of(m.edges.size());
    for (std::uint32_t fi = 0; fi < m.faces.size(); ++fi) {
      for (const brep::Loop& loop : m.faces[fi].loops) {
        for (const brep::CoEdge& ce : loop.coedges) {
          if (ce.edge >= faces_of.size()) continue;
          std::vector<std::uint32_t>& list = faces_of[ce.edge];
          if (std::find(list.begin(), list.end(), fi) == list.end()) list.push_back(fi);
        }
      }
    }
    j.key("edges").begin_array();
    for (std::size_t ei = 0; ei < m.edges.size(); ++ei) {
      const brep::Edge& e = m.edges[ei];
      const bool has_curve = e.curve < m.curves.size();
      points.clear();
      const bool drawn = brep::edge_polyline(m, e, stats.chord_tolerance, points);
      if (!drawn) {
        // What is known of it: its two ends.
        if (e.v0 < m.vertices.size()) points.push_back(m.vertices[e.v0].point);
        if (e.v1 < m.vertices.size()) points.push_back(m.vertices[e.v1].point);
        ++stats.edges_not_drawn;
      } else {
        stats.segments += points.size() - 1;
      }
      ++stats.edges;
      j.begin_object(true);
      j.key("id").count(e.source.entity_id);
      j.key("curve").text(
          brep::to_string(has_curve ? m.curves[e.curve].kind : brep::CurveKind::Unsupported));
      j.key("curve_id").count(has_curve ? m.curves[e.curve].source.entity_id : 0);
      j.key("curve_type")
          .text(has_curve ? m.curves[e.curve].source.entity_type : std::string_view());
      j.key("faces").begin_array();
      for (std::uint32_t fi : faces_of[ei]) j.count(fi);
      j.end_array();
      j.key("drawn").flag(drawn);
      j.key("points").begin_array();
      for (const Vec3& p : points) j.single(p.x).single(p.y).single(p.z);
      j.end_array();
      j.end_object();
    }
    j.end_array();
    j.end_object();
  }
  j.end_array();

  // Every place where the assembly puts a part.
  std::vector<char> placed(r.parts.size(), 0);
  j.key("instances").begin_array();
  stats.instances_complete = io::visit(r.assembly, kMaxInstances, [&](const io::Placed& node) {
    const std::int32_t part = r.assembly.components[node.component].part;
    if (part < 0 || static_cast<std::size_t>(part) >= r.parts.size()) return;
    placed[static_cast<std::size_t>(part)] = 1;
    std::string path;
    for (const io::Occurrence* o : node.path) path += (path.empty() ? "" : " / ") + o->name;
```
*… 24 more lines: [apps/fg/view.cpp:44-147](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.cpp:44)*
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[Placeholders for the title, the report and the model that fg view fills in]] - `references` [INFERRED]
- [[ViewStats]] - `references` [EXTRACTED]
- [[matrix()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[string_16]] - `references` [EXTRACTED]
- [[view.cpp]] - `contains` [EXTRACTED]
- [[view_page()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder