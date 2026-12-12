---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# api/checks.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/checks.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp) · 385 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (385 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/api/checks.h"
>
> #include <algorithm>
> #include <cmath>
> #include <utility>
>
> namespace fg::api {
> namespace {
>
> void put(JsonWriter& w, const Vec3& v) {
>   w.begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
> }
>
> void put_index(JsonWriter& w, std::size_t index) {
>   if (index == scan::kNone) {
>     w.null();
>   } else {
>     w.count(index);
>   }
> }
>
> const char* status_name(eval::Status s) {
>   switch (s) {
>     case eval::Status::Certified:
>       return "certified";
>     case eval::Status::BoundOnly:
>       return "bound_only";
>     case eval::Status::Unknown:
>       return "unknown";
>   }
>   return "unknown";
> }
>
> Vec3 unit(const Vec3& v) {
>   const double length = norm(v);
>   return length > 0.0 && std::isfinite(length) ? v / length : Vec3{0.0, 0.0, 1.0};
> }
>
> void add(std::vector<PatchId>& out, const PatchId& p) {
>   if (!p.none()) out.push_back(p);
> }
>
> }  // namespace
>
> // --------------------------------------------------------------------------------- curvature
> query::Curvature curvature(const Scene& scene, const Vec3& p) {
>   if (scene.program == nullptr) {
>     query::Curvature none;
>     none.why = "the model has no field";
>     return none;
>   }
>   return query::curvature(*scene.program, p);
> }
>
> void write_json(const query::Curvature& c, JsonWriter& w) {
>   w.begin_object();
>   w.key("found").flag(c.found);
>   w.key("by").text(query::to_string(c.by));
>   w.key("why").text(c.why);
>   if (c.found) {
>     w.key("k1").number(c.k1);
>     w.key("k2").number(c.k2);
>     // A radius where the surface bends, none where it is straight. Above 0: the centre is on
>     // the side of the material.
>     w.key("r1");
>     if (c.k1 != 0.0) {
>       w.number(query::Curvature::radius(c.k1));
>     } else {
>       w.null();
>     }
>     w.key("r2");
>     if (c.k2 != 0.0) {
>       w.number(query::Curvature::radius(c.k2));
>     } else {
>       w.null();
>     }
>     w.key("d1");
>     put(w, c.d1);
>     w.key("d2");
>     put(w, c.d2);
>     w.key("normal");
>     put(w, c.normal);
>     w.key("point");
>     put(w, c.point);
>     w.key("face").text(to_text(c.patch));
>     w.key("off").number(c.off);
>     w.key("status").text(status_name(c.status));
>   }
>   w.key("evaluations").count(c.evaluations);
>   w.end_object();
> }
>
> // -------------------------------------------------------------------------------------- scan
> ScanReport scan_report(std::span<const eval::Sample> samples, const io::TriangleMesh& scan,
>                        const view::WitnessCache& points, const ScanOptions& options) {
>   ScanReport r;
>   r.read_out = scan::read_out(samples);
>   r.spacing = points.cells.size;
>   std::vector<Vec3> places;
>   std::vector<PatchId> faces;
>   std::vector<Vec3> normals;
>   places.reserve(points.points.size());
>   faces.reserve(points.points.size());
>   normals.reserve(points.points.size());
>   for (const view::Witness& w : points.points) {
>     places.push_back(w.point);
>     faces.push_back(w.patch);
>     normals.push_back(w.normal);
>   }
>   const double reach = options.reach > 0.0 ? options.reach : r.spacing;
>   // With the normals: a face the scan never saw is not counted as shown along its edges.
>   r.coverage = scan::coverage(places, faces, scan, reach, normals);
>   return r;
> }
>
> void write_json(const ScanReport& r, JsonWriter& w) {
>   const scan::ReadOut& o = r.read_out;
>   w.begin_object();
>   w.key("samples").count(o.samples);
>   // The three classes add up to the samples, and no number of one is made from another.
>   w.key("certified").begin_object(true);
>   w.key("count").count(o.certified);
>   w.key("most_out").number(o.most_out);
>   w.key("most_in").number(o.most_in);
>   w.key("mean_size").number(o.mean_size);
>   w.key("widest_bound").number(o.widest_bound);
>   w.key("worst");
>   put_index(w, o.worst);
>   w.end_object();
>   w.key("bound_only").begin_object(true);
>   w.key("count").count(o.bound_only);
>   w.key("at_least").number(o.at_least);
>   w.key("farthest");
>   put_index(w, o.farthest);
>   w.end_object();
>   w.key("unknown").count(o.unknown);
>   const scan::Coverage& c = r.coverage;
>   w.key("coverage").begin_object();
>   w.key("note").text(c.note);
>   w.key("spacing").number(r.spacing);
>   w.key("reach").number(c.reach);
>   w.key("points").count(c.points);
>   w.key("covered").count(c.covered);
>   w.key("flagged").count(c.flagged);
>   w.key("faces").begin_array();
>   for (const scan::FaceCover& f : c.faces) {
>     w.begin_object(true);
>     w.key("face").text(to_text(f.face));
>     w.key("points").count(f.points);
>     w.key("covered").count(f.covered);
>     w.key("share").number(f.share());
>     w.key("flagged").flag(f.flagged());
>     w.end_object();
>   }
>   w.end_array();
>   w.end_object();
>   w.end_object();
> }
>
> // --------------------------------------------------------------------------------------- dfm
> const char* to_string(DfmCheck c) noexcept {
>   switch (c) {
>     case DfmCheck::Walls:
>       return "walls";
>     case DfmCheck::Corners:
>       return "corners";
>     case DfmCheck::Reach:
>       return "reach";
>     case DfmCheck::Clearance:
>       return "clearance";
>   }
>   return "walls";
> }
>
> bool dfm_check(std::string_view text, DfmCheck& out) {
>   for (const DfmCheck c :
>        {DfmCheck::Walls, DfmCheck::Corners, DfmCheck::Reach, DfmCheck::Clearance}) {
>     if (text == to_string(c)) {
>       out = c;
>       return true;
>     }
>   }
>   return false;
> }
>
> DfmReport dfm(const Scene& scene, const DfmRequest& request, unsigned threads, JobContext& job) {
>   DfmReport r;
>   r.check = request.check;
>   if (scene.program == nullptr) {
>     r.note = "the model has no field";
>     return r;
>   }
>   const std::unique_ptr<eval::Evaluator> evaluator =
>       eval::make_reference_evaluator(scene.program, std::max(1U, threads));
>   const dfm::Body body{scene.program.get(), evaluator.get()};
>   std::unique_ptr<eval::Evaluator> other_evaluator;
>   dfm::Body other;
>   if (request.other != nullptr && request.other->program != nullptr) {
>     other_evaluator = eval::make_reference_evaluator(request.other->program, std::max(1U, threads));
>     other = {request.other->program.get(), other_evaluator.get()};
>   }
>   if (request.check == DfmCheck::Clearance) {
>     if (other.program == nullptr) {
>       r.note = "a clearance is between two bodies: the second one is missing or has no field";
>       return r;
>     }
>     r.clearance = dfm::clearance(body, other, request.clearance, job);
>     return r;
>   }
>   if (request.check == DfmCheck::Walls && !(request.under > 0.0)) {
>     r.note = "a thickness above 0 is needed: what is thinner is listed";
>     return r;
>   }
>   if (request.check == DfmCheck::Corners && !(request.tool_radius > 0.0)) {
>     r.note = "a tool radius above 0 is needed";
>     return r;
>   }
>   // The points the part is looked at: one for every cell its surface passes through.
>   view::WitnessOptions how;
>   how.spacing = request.spacing;
>   how.pieces = false;  // the points are places to measure at, not drawn
>   if (!(how.spacing > 0.0)) {
>     // Coarser than a picture needs: a check is asked again and again while a part is designed.
>     const Box3& box = scene.program->bounds;
>     if (box.is_finite()) {
>       how.spacing =
>           std::max({box.hi.x - box.lo.x, box.hi.y - box.lo.y, box.hi.z - box.lo.z}) / 96.0;
>     }
>   }
>   const view::WitnessCache cache = view::witnesses(*scene.program, *evaluator, how, job);
>   r.spacing = cache.cells.size;
>   if (cache.points.empty()) {
>     r.note = cache.note.empty() ? "the part has no surface to look at" : cache.note;
>     return r;
>   }
>   switch (request.check) {
>     case DfmCheck::Walls:
>       r.walls = dfm::thin_walls(body, cache.points, request.under, job);
>       break;
>     case DfmCheck::Corners: {
>       mesh::ExportOptions cells;
>       cells.cell = r.spacing;
>       const mesh::ExportMesh mesh = mesh::export_mesh(*scene.program, *evaluator, cells, job);
>       if (mesh.triangles.empty()) {
>         r.note = mesh.note.empty() ? "the part has no surface to look at" : mesh.note;
>         return r;
>       }
>       const mesh::Creases creases = mesh::creases(*scene.program, *evaluator, mesh);
>       r.corners = dfm::corners(body, creases, cache.points, request.tool_radius, unit(request.way));
>       break;
>     }
>     case DfmCheck::Reach:
>       r.reach = dfm::reach(body, other, cache.points, unit(request.way), request.reach, job);
>       break;
>     case DfmCheck::Clearance:
>       break;
>   }
>   return r;
> }
>
> void write_json(const DfmReport& r, JsonWriter& w) {
>   w.begin_object();
>   w.key("check").text(to_string(r.check));
>   w.key("note").text(r.note);
>   w.key("spacing").number(r.spacing);
>   switch (r.check) {
>     case DfmCheck::Clearance: {
>       const dfm::Clearance& c = r.clearance;
>       w.key("relation").text(dfm::to_string(c.relation));
>       // A certified interval for bodies that are apart. For bodies that touch, the upper end
>       // is a bound and nothing more: 0 cannot be told from very near.
>       w.key("status").text(c.relation == dfm::Relation::Unknown    ? "unknown"
>                            : c.relation == dfm::Relation::Touching ? "bound_only"
>                                                                    : "certified");
>       w.key("least").number(c.least);
>       w.key("most").number(c.most);
>       w.key("reached").flag(c.reached);
>       w.key("on_a");
>       put(w, c.on_a);
>       w.key("on_b");
>       put(w, c.on_b);
>       if (c.relation == dfm::Relation::Cutting) {
>         w.key("inside_both");
>         put(w, c.inside_both);
>       }
>       w.key("asked").count(c.asked);
>       w.key("why").text(c.note);
>       break;
>     }
>     case DfmCheck::Walls: {
>       const dfm::Walls& walls = r.walls;
>       w.key("under").number(walls.under);
>       w.key("points").count(walls.points);
>       w.key("skipped").count(walls.skipped);
>       w.key("asked").count(walls.asked);
>       w.key("why").text(walls.note);
>       w.key("thin").begin_array();
>       for (const dfm::ThinWall& t : walls.thin) {
>         w.begin_object(true);
>         w.key("face").text(to_text(t.face));
>         w.key("opposite").text(to_text(t.opposite));
>         w.key("least").number(t.least);
>         w.key("bound").number(t.bound);
>         w.key("status").text("certified");  // the thickness is within `bound` of `least`
>         w.key("at");
>         put(w, t.at);
>         w.key("points").count(t.points);
>         w.end_object();
>       }
>       w.end_array();
>       break;
>     }
>     case DfmCheck::Corners: {
>       const dfm::Corners& corners = r.corners;
>       w.key("tool_radius").number(corners.tool_radius);
>       w.key("tool_way");
>       put(w, corners.tool_way);
>       w.key("refused").count(corners.refused);
>       w.key("asked").count(corners.asked);
>       w.key("corners").begin_array();
>       for (const dfm::Corner& c : corners.corners) {
>         w.begin_object(true);
>         w.key("sharp").flag(c.sharp);
>         w.key("radius").number(c.radius);
>         // The radius of a round face comes from the curvature of that one face at the point
>         // (query::curvature). A sharp edge has none.
>         w.key("status").text(c.sharp ? "edge" : "from_curvature");
>         w.key("fits").flag(c.fits);
>         w.key("a").text(to_text(c.a));
>         w.key("b");
>         if (c.b.none()) {
>           w.null();
>         } else {
>           w.text(to_text(c.b));
>         }
>         w.key("at");
>         put(w, c.at);
>         w.key("points").count(c.points);
>         w.end_object();
>       }
>       w.end_array();
>       break;
>     }
>     case DfmCheck::Reach: {
>       const dfm::Reach& reach = r.reach;
>       w.key("way");
>       put(w, reach.way);
>       w.key("lift").number(reach.lift);
>       w.key("rays").count(reach.rays);
>       w.key("asked").count(reach.asked);
>       w.key("unreached").count(reach.unreached);
>       w.key("why").text(reach.note);
>       w.key("faces").begin_array();
>       for (const dfm::FaceReach& f : reach.faces) {
>         w.begin_object(true);
>         w.key("face").text(to_text(f.face));
>         w.key("points").count(f.points);
>         w.key("reached").count(f.reached);
>         w.key("share").number(f.share());
>         w.key("status").text("counted");  // lines followed through the field, each one proven
>         w.end_object();
>       }
>       w.end_array();
>       break;
>     }
>   }
>   w.end_object();
> }
>
> std::vector<PatchId> faces_of(const DfmReport& r) {
>   std::vector<PatchId> out;
>   for (const dfm::ThinWall& t : r.walls.thin) {
>     add(out, t.face);
>     add(out, t.opposite);
>   }
>   for (const dfm::Corner& c : r.corners.corners) {
>     add(out, c.a);
>     add(out, c.b);
>   }
>   for (const dfm::FaceReach& f : r.reach.faces) add(out, f.face);
>   return out;
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[add()_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[curvature()]] - `contains` [EXTRACTED]
- [[dfm()]] - `contains` [EXTRACTED]
- [[dfm_check()]] - `contains` [EXTRACTED]
- [[faces_of()_1]] - `contains` [EXTRACTED]
- [[put()_6]] - `contains` [EXTRACTED]
- [[put_index()]] - `contains` [EXTRACTED]
- [[scan_report()]] - `contains` [EXTRACTED]
- [[status_name()]] - `contains` [EXTRACTED]
- [[to_string()_7]] - `contains` [EXTRACTED]
- [[unit()_8]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[write_json()_2]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390