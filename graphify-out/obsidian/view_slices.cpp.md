---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 144"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# view_slices.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/view_slices.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp) · 316 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- 2026-12-07 · `ff5a1bbd8` · Engine: designed parts give exact distances and run on the GPU
- 2026-12-07 · `a17c305d6` · fg view and fg probe use the GPU
- 2026-12-07 · `a98fbe217` · fg fingerprint and fg view: the formula of a shape file
- 2026-12-06 · `098ece88e` · fg view: shaded surface for shape files, legends with scales, layout
- 2026-12-05 · `bfdd35604` · api, fg: a shape file loads, is probed and is cut like a STEP file
- 2026-12-05 · `7974c240b` · fg view: slices through the field, drawn in the 3D view

Opening comment:

```cpp
// The slices of `fg view`: where the planes are, their evaluation as one job, and their JSON.
```

> [!abstract]- Full source (316 lines)
> ```cpp
> // The slices of `fg view`: where the planes are, their evaluation as one job, and their JSON.
> #include <algorithm>
> #include <cmath>
> #include <cstring>
> #include <limits>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/graph/fingerprint.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/prim/primitive.h"
> #include "view.h"
>
> namespace fg::cli {
> namespace {
>
> // Bytes as base64 text.
> std::string base64(const std::vector<unsigned char>& bytes) {
>   static const char kDigits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
>   std::string out;
>   out.reserve((bytes.size() + 2) / 3 * 4);
>   for (std::size_t i = 0; i < bytes.size(); i += 3) {
>     const std::size_t n = std::min<std::size_t>(3, bytes.size() - i);
>     std::uint32_t v = 0;
>     for (std::size_t k = 0; k < 3; ++k) v = (v << 8) | (k < n ? bytes[i + k] : 0U);
>     out += kDigits[(v >> 18) & 63];
>     out += kDigits[(v >> 12) & 63];
>     out += n > 1 ? kDigits[(v >> 6) & 63] : '=';
>     out += n > 2 ? kDigits[v & 63] : '=';
>   }
>   return out;
> }
>
> // The bytes of a number, lowest first, whatever the machine.
> template <typename Bits>
> void put(std::vector<unsigned char>& out, Bits bits) {
>   for (std::size_t k = 0; k < sizeof(Bits); ++k) {
>     out.push_back(static_cast<unsigned char>((bits >> (8 * k)) & 0xff));
>   }
> }
> void put_f64(std::vector<unsigned char>& out, double v) {
>   std::uint64_t bits = 0;
>   std::memcpy(&bits, &v, sizeof bits);
>   put(out, bits);
> }
> void put_f32(std::vector<unsigned char>& out, double v) {
>   const float f = static_cast<float>(v);
>   std::uint32_t bits = 0;
>   std::memcpy(&bits, &f, sizeof bits);
>   put(out, bits);
> }
> // As a float32 that is not below the number: a bound stays a bound.
> void put_f32_up(std::vector<unsigned char>& out, double v) {
>   float f = static_cast<float>(v);
>   if (static_cast<double>(f) < v) f = std::nextafter(f, std::numeric_limits<float>::infinity());
>   std::uint32_t bits = 0;
>   std::memcpy(&bits, &f, sizeof bits);
>   put(out, bits);
> }
>
> void vector(JsonWriter& j, const Vec3& v) {
>   j.begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
> }
>
> }  // namespace
>
> Slices plan_slices(const api::Scene& scene, unsigned per_axis, unsigned points) {
>   Slices out;
>   if (per_axis == 0) {
>     out.note = "no slices were asked for";
>     return out;
>   }
>   if (scene.program == nullptr) {
>     out.note = "the model has no field: there is nothing to cut";
>     return out;
>   }
>   const Box3 box = scene.program->bounds;
>   const Vec3 size = box.hi - box.lo;
>   const double longest = std::max({size.x, size.y, size.z});
>   if (!std::isfinite(longest) || !(longest > 0.0)) {
>     out.note =
>         "the field has no box to cut through: a solid has a face of which nothing says "
>         "how far it reaches";
>     return out;
>   }
>   points = std::max(points, 2U);
>   const double pad = 0.15 * longest;
>   const Vec3 centre = 0.5 * (box.lo + box.hi);
>   const Vec3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
>   const double sizes[3] = {size.x, size.y, size.z};
>   const double lows[3] = {box.lo.x, box.lo.y, box.lo.z};
>   for (int a = 0; a < 3; ++a) {
>     // The plane's own x and y are the two model axes that follow, so that x cross y is the axis.
>     const int u = (a + 1) % 3;
>     const int v = (a + 2) % 3;
>     const double width = sizes[u] + 2 * pad;
>     const double height = sizes[v] + 2 * pad;
>     const double step = std::max(width, height) / (points - 1);
>     for (unsigned k = 0; k < per_axis; ++k) {
>       Slice s;
>       s.axis = "xyz"[a];
>       s.at = lows[a] + (k + 0.5) / per_axis * sizes[a];
>       Vec3 origin = centre;
>       (a == 0 ? origin.x : a == 1 ? origin.y : origin.z) = s.at;
>       s.request.plane = Frame3{origin, axes[u], axes[v], axes[a]};
>       s.request.width = width;
>       s.request.height = height;
>       s.request.nx = std::max(2U, static_cast<unsigned>(std::lround(width / step)) + 1);
>       s.request.ny = std::max(2U, static_cast<unsigned>(std::lround(height / step)) + 1);
>       out.list.push_back(std::move(s));
>     }
>   }
>   return out;
> }
>
> bool evaluate_slices(api::Engine& engine, const std::shared_ptr<const api::Scene>& scene,
>                      Slices& slices, std::string& why) {
>   std::vector<Vec3> all;
>   for (const Slice& s : slices.list) {
>     const std::vector<Vec3> points = query::slice_points(s.request);
>     all.insert(all.end(), points.begin(), points.end());
>   }
>   if (all.empty()) return true;
>   // One solid is quick with every bit. The time for several is the sum of theirs, and a design
>   // can have fitted edges, which are slow. So there the GPU may answer, if the engine has one.
>   // Every point shows its own bound.
>   eval::EvalOptions options;
>   const bool several =
>       scene->program != nullptr && (scene->program->leaves.size() > 1 || scene->faces != nullptr);
>   options.within_mm = several ? 0.001 : 0.0;
>   const auto job = engine.evaluate(scene, std::move(all), options);
>   const api::JobState state = job->wait();
>   if (state != api::JobState::Succeeded) {
>     why = state == api::JobState::Failed ? job->failure() : "cancelled";
>     return false;
>   }
>   const std::span<const eval::Sample> samples = job->samples();
>   std::size_t at = 0;
>   for (Slice& s : slices.list) {
>     const std::size_t n = std::size_t{s.request.nx} * s.request.ny;
>     s.samples.assign(samples.begin() + static_cast<std::ptrdiff_t>(at),
>                      samples.begin() + static_cast<std::ptrdiff_t>(at + n));
>     at += n;
>   }
>   return true;
> }
>
> std::uint32_t PatchTable::index(const eval::PatchId& p) {
>   const auto [it, fresh] = index_.try_emplace({p.node(), p.face(), p.instance()}, 0U);
>   if (fresh) {
>     list_.push_back(p);
>     it->second = static_cast<std::uint32_t>(list_.size());
>   }
>   return it->second;
> }
>
> void patch_json(const api::Scene& scene, const eval::PatchId& p, JsonWriter& j) {
>   const api::PatchInfo info = api::describe(scene, p);
>   if (!info.known) {
>     // Not an imported solid: a primitive of the graph, named by its node.
>     const graph::Node* node = scene.graph.find(graph::NodeId{p.node()});
>     if (node == nullptr) {
>       j.null();
>       return;
>     }
>     j.begin_object(true);
>     j.key("node").count(node->id.v);
>     j.key("kind").text(graph::kind_name(node->kind));
>     j.key("name").text(node->name);
>     j.key("face").count(p.face());
>     // The side as a person calls it, and the node that puts it there.
>     const bool primitive = static_cast<int>(node->kind) < prim::kShapeCount;
>     j.key("side").text(
>         primitive ? std::string(prim::face_name(static_cast<prim::Shape>(node->kind), p.face()))
>                   : "face " + std::to_string(p.face()));
>     std::string path;
>     if (p.instance() < scene.program->instances.size()) {
>       for (const graph::NodeId id : scene.program->instances[p.instance()].path) {
>         const graph::Node* placing = scene.graph.find(id);
>         if (placing == nullptr) continue;
>         path += (path.empty() ? "" : " / ") +
>                 (placing->name.empty() ? "node " + std::to_string(id.v) : placing->name);
>       }
>     }
>     j.key("path").text(path);
>     j.end_object();
>     return;
>   }
>   const io::Part& part = scene.import.parts[info.part];
>   j.begin_object(true);
>   j.key("part").text(part.name);
>   j.key("part_index").count(info.part);
>   j.key("path").text(api::path_text(scene, info));
>   if (info.has_face) {
>     const brep::Face& face = part.model.faces[info.face];
>     j.key("face").count(info.face);
>     j.key("id").count(face.source.entity_id);
>     j.key("type").text(face.source.entity_type);
>     j.key("surface").text(face.surface < part.model.surfaces.size()
>                               ? brep::to_string(part.model.surfaces[face.surface].kind)
>                               : "");
>   }
>   j.end_object();
> }
>
> std::string view_slices_json(const api::Scene& scene, const Slices& slices,
>                              const mesh::Surface* surface) {
>   PatchTable table;
>   JsonWriter j;
>   j.begin_object();
>   j.key("note").text(slices.note);
>   if (scene.import.file.format == "fieldgeom shape" && scene.program != nullptr) {
>     const graph::Fingerprint print = graph::fingerprint(scene.graph, scene.root);
>     j.key("fingerprint").begin_object();
>     j.key("code").text(print.code);
>     j.key("complete").flag(print.complete);
>     j.key("missing").text(print.missing);
>     j.key("formula").text(print.formula);
>     j.key("place").text(print.place);
>     j.end_object();
>   }
>   // What the field cannot answer, as building it found.
>   j.key("diagnostics").begin_array();
>   Diagnostics found = scene.diagnostics;
>   scene.no_faces(found);
>   for (const Diagnostic& d : found.items()) {
>     j.begin_object();
>     j.key("severity").text(to_string(d.severity));
>     j.key("code").text(d.code);
>     j.key("id").count(d.entity_id);
>     j.key("message").text(d.message);
>     j.key("effect").text(d.effect);
>     j.end_object();
>   }
>   j.end_array();
>   j.key("list").begin_array();
>   for (const Slice& s : slices.list) {
>     if (s.samples.size() != std::size_t{s.request.nx} * s.request.ny) continue;
>     std::vector<unsigned char> value;
>     std::vector<unsigned char> bound;
>     std::vector<unsigned char> patch;
>     std::vector<unsigned char> status;
>     for (const eval::Sample& sample : s.samples) {
>       put_f64(value, sample.value);
>       put_f32_up(bound, sample.error_bound);
>       put(patch, table.index(sample.patch));
>       status.push_back(static_cast<unsigned char>(sample.status));
>     }
>     j.begin_object();
>     j.key("axis").text(std::string(1, s.axis));
>     j.key("at").number(s.at);
>     j.key("origin");
>     vector(j, s.request.plane.origin);
>     j.key("u");
>     vector(j, s.request.plane.x);
>     j.key("v");
>     vector(j, s.request.plane.y);
>     j.key("width").number(s.request.width);
>     j.key("height").number(s.request.height);
>     j.key("nx").count(s.request.nx);
>     j.key("ny").count(s.request.ny);
>     j.key("value").text(base64(value));
>     j.key("bound").text(base64(bound));
>     j.key("patch").text(base64(patch));
>     j.key("status").text(base64(status));
>     j.end_object();
>   }
>   j.end_array();
>
>   // The drawn surface. Its faces are numbered in the same table as those of the slices, so that a
>   // face has one colour in both.
>   j.key("surface");
>   if (surface == nullptr) {
>     j.null();
>   } else {
>     std::vector<unsigned char> point;
>     std::vector<unsigned char> normal;
>     std::vector<unsigned char> patch;
>     std::vector<unsigned char> triangle;
>     for (std::size_t i = 0; i < surface->points.size(); ++i) {
>       const Vec3& p = surface->points[i];
>       const Vec3& n = surface->normals[i];
>       for (const double v : {p.x, p.y, p.z}) put_f32(point, v);
>       // Four signed bytes, the last one empty: enough for light and shadow.
>       for (const double v : {n.x, n.y, n.z, 0.0}) {
>         normal.push_back(static_cast<unsigned char>(std::lround(127.0 * v) & 0xff));
>       }
>       put(patch, table.index(surface->patches[surface->patch[i]]));
>     }
>     for (const std::uint32_t t : surface->triangles) put(triangle, t);
>     j.begin_object();
>     j.key("note").text(surface->note);
>     j.key("tolerance").number(surface->tolerance);
>     j.key("smallest_cell").number(surface->smallest_cell);
>     j.key("probed").count(surface->probed);
>     j.key("farthest").number(surface->farthest);
>     j.key("no_bound").count(surface->no_bound);
>     j.key("open").count(surface->open);
>     j.key("suspect").count(surface->suspect);
>     j.key("limited").flag(surface->limited);
>     j.key("points").text(base64(point));
>     j.key("normals").text(base64(normal));
>     j.key("faces").text(base64(patch));
>     j.key("triangles").text(base64(triangle));
>     j.end_object();
>   }
>
>   j.key("patches").begin_array();
>   j.null();
>   for (const eval::PatchId& p : table.list()) patch_json(scene, p, j);
>   j.end_array();
>   j.end_object();
>   return j.take();
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Model_29]] - `imports` [EXTRACTED]
- [[PatchTableindex()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[base64()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[evaluate_slices()]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[patch_json()]] - `contains` [EXTRACTED]
- [[plan_slices()]] - `contains` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[put()_1]] - `contains` [EXTRACTED]
- [[put_f32()]] - `contains` [EXTRACTED]
- [[put_f32_up()]] - `contains` [EXTRACTED]
- [[put_f64()]] - `contains` [EXTRACTED]
- [[vector()_1]] - `contains` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]
- [[view_slices_json()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144