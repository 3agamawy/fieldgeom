---
source_file: "apps/fg/view.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# view.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/view.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.cpp) · 182 lines

Recent commits:

- 2026-12-07 · `0663b9c53` · fg view: the fingerprint of every solid, with its equation
- 2026-12-05 · `7974c240b` · fg view: slices through the field, drawn in the 3D view
- 2026-12-03 · `1f4a21ed9` · P1: inspection report, engine facade, fg inspect and fg view

> [!abstract]- Full source (182 lines)
> ```cpp
> #include "view.h"
>
> #include <algorithm>
> #include <vector>
>
> #include "fieldgeom/brep/fingerprint.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::cli {
> namespace {
>
> // The page itself: apps/fg/view_page.html, turned into bytes at build time.
> const unsigned char kPage[] = {
> #include "view_page.inc"
> };
>
> constexpr std::uint64_t kMaxInstances = 200'000;
>
> std::string html_text(std::string_view s) {
>   std::string out;
>   for (const char c : s) {
>     if (c == '&') {
>       out += "&amp;";
>     } else if (c == '<') {
>       out += "&lt;";
>     } else if (c == '>') {
>       out += "&gt;";
>     } else {
>       out += c;
>     }
>   }
>   return out;
> }
>
> void matrix(JsonWriter& j, const Transform& t) {
>   j.begin_array(true);
>   for (const Vec3& v : {t.origin, t.x, t.y, t.z}) j.number(v.x).number(v.y).number(v.z);
>   j.end_array();
> }
>
> }  // namespace
>
> std::string view_model_json(const io::ImportResult& r, const io::ModelExtent& extent,
>                             ViewStats& stats) {
>   stats = {};
>   // Fine enough for a screen: a four-thousandth of the model's size.
>   const double size = extent.total.valid ? norm(extent.total.max - extent.total.min) : 0.0;
>   stats.chord_tolerance = size > 0.0 ? size / 4000.0 : 0.01;
>
>   JsonWriter j;
>   j.begin_object();
>   j.key("view_version").integer(1);
>   j.key("chord_tolerance_mm").number(stats.chord_tolerance);
>   j.key("parts").begin_array();
>   std::vector<Vec3> points;
>   for (const io::Part& part : r.parts) {
>     const brep::Model& m = part.model;
>     j.begin_object();
>     j.key("name").text(part.name);
>     j.key("fingerprints").begin_array();  // one per solid
>     for (std::uint32_t s = 0; s < m.solids.size(); ++s) {
>       const brep::Fingerprint print = brep::fingerprint(m, s);
>       j.begin_object(true);
>       j.key("code").text(print.code);
>       j.key("complete").flag(print.complete);
>       j.key("missing").text(print.missing);
>       j.key("equation").text(print.equation);
>       j.end_object();
>     }
>     j.end_array();
>     j.key("faces").begin_array();
>     for (const brep::Face& f : m.faces) {
>       const brep::SurfaceKind kind = f.surface < m.surfaces.size() ? m.surfaces[f.surface].kind
>                                                                    : brep::SurfaceKind::Unsupported;
>       j.begin_array(true).count(f.source.entity_id).text(brep::to_string(kind)).end_array();
>     }
>     j.end_array();
>     // The faces that use each edge.
>     std::vector<std::vector<std::uint32_t>> faces_of(m.edges.size());
>     for (std::uint32_t fi = 0; fi < m.faces.size(); ++fi) {
>       for (const brep::Loop& loop : m.faces[fi].loops) {
>         for (const brep::CoEdge& ce : loop.coedges) {
>           if (ce.edge >= faces_of.size()) continue;
>           std::vector<std::uint32_t>& list = faces_of[ce.edge];
>           if (std::find(list.begin(), list.end(), fi) == list.end()) list.push_back(fi);
>         }
>       }
>     }
>     j.key("edges").begin_array();
>     for (std::size_t ei = 0; ei < m.edges.size(); ++ei) {
>       const brep::Edge& e = m.edges[ei];
>       const bool has_curve = e.curve < m.curves.size();
>       points.clear();
>       const bool drawn = brep::edge_polyline(m, e, stats.chord_tolerance, points);
>       if (!drawn) {
>         // What is known of it: its two ends.
>         if (e.v0 < m.vertices.size()) points.push_back(m.vertices[e.v0].point);
>         if (e.v1 < m.vertices.size()) points.push_back(m.vertices[e.v1].point);
>         ++stats.edges_not_drawn;
>       } else {
>         stats.segments += points.size() - 1;
>       }
>       ++stats.edges;
>       j.begin_object(true);
>       j.key("id").count(e.source.entity_id);
>       j.key("curve").text(
>           brep::to_string(has_curve ? m.curves[e.curve].kind : brep::CurveKind::Unsupported));
>       j.key("curve_id").count(has_curve ? m.curves[e.curve].source.entity_id : 0);
>       j.key("curve_type")
>           .text(has_curve ? m.curves[e.curve].source.entity_type : std::string_view());
>       j.key("faces").begin_array();
>       for (std::uint32_t fi : faces_of[ei]) j.count(fi);
>       j.end_array();
>       j.key("drawn").flag(drawn);
>       j.key("points").begin_array();
>       for (const Vec3& p : points) j.single(p.x).single(p.y).single(p.z);
>       j.end_array();
>       j.end_object();
>     }
>     j.end_array();
>     j.end_object();
>   }
>   j.end_array();
>
>   // Every place where the assembly puts a part.
>   std::vector<char> placed(r.parts.size(), 0);
>   j.key("instances").begin_array();
>   stats.instances_complete = io::visit(r.assembly, kMaxInstances, [&](const io::Placed& node) {
>     const std::int32_t part = r.assembly.components[node.component].part;
>     if (part < 0 || static_cast<std::size_t>(part) >= r.parts.size()) return;
>     placed[static_cast<std::size_t>(part)] = 1;
>     std::string path;
>     for (const io::Occurrence* o : node.path) path += (path.empty() ? "" : " / ") + o->name;
>     if (path.empty()) path = r.assembly.components[node.component].name;
>     j.begin_object(true);
>     j.key("part").integer(part);
>     j.key("path").text(path);
>     j.key("matrix");
>     matrix(j, node.to_root);
>     j.end_object();
>     ++stats.instances;
>   });
>   for (std::size_t p = 0; p < r.parts.size(); ++p) {
>     if (placed[p]) continue;
>     j.begin_object(true);
>     j.key("part").count(p);
>     j.key("path").text(r.parts[p].name);
>     j.key("matrix");
>     matrix(j, Transform{});
>     j.end_object();
>     ++stats.instances;
>   }
>   j.end_array();
>   j.key("instances_complete").flag(stats.instances_complete);
>   j.end_object();
>   return j.take();
> }
>
> std::string view_page(const io::ImportResult& r, const io::ModelExtent& extent, ViewStats& stats,
>                       const std::string& slices_json) {
>   // The page is cut at its four marks first, so that nothing a file says can pose as a mark.
>   const std::string_view page(reinterpret_cast<const char*>(kPage), sizeof kPage);
>   const std::string_view marks[] = {"<!--FG_TITLE-->", "/*FG_REPORT*/", "/*FG_MODEL*/",
>                                     "/*FG_SLICES*/"};
>   const std::string fill[] = {html_text(io::base_name(r.file.name)), io::report_json(r, extent),
>                               view_model_json(r, extent, stats), slices_json};
>   std::string out;
>   std::size_t from = 0;
>   for (std::size_t i = 0; i < 4; ++i) {
>     const std::size_t at = page.find(marks[i], from);
>     if (at == std::string_view::npos) break;
>     out.append(page, from, at - from);
>     out += fill[i];
>     from = at + marks[i].size();
>   }
>   out.append(page, from, page.size() - from);
>   return out;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brepfingerprint.h]] - `imports` [EXTRACTED]
- [[html_text()_1]] - `contains` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[matrix()]] - `contains` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]
- [[view_model_json()]] - `contains` [EXTRACTED]
- [[view_page()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344