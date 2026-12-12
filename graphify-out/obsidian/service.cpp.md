---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# service.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/service.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp) · 1,444 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `d1fc275f6` · Service: share on the local network with --listen (item 11)
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `c1bba184b` · Count the points the card leaves to the processor by reason
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- and 2 earlier

> [!abstract]- Full source (1,444 lines)
> ```cpp
> #include "service.h"
>
> #include <algorithm>
> #include <charconv>
> #include <chrono>
> #include <cmath>
> #include <cstdint>
> #include <map>
> #include <mutex>
> #include <optional>
> #include <random>
> #include <span>
> #include <stdexcept>
> #include <thread>
> #include <utility>
> #include <vector>
>
> #include "face.h"
> #include "features_command.h"
> #include "fieldgeom/api/checks.h"
> #include "fieldgeom/api/document.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
> #include "fieldgeom/graph/fingerprint.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/io/stl.h"
> #include "fieldgeom/query/query.h"
> #include "fingerprint.h"
> #include "http.h"
> #include "pack.h"
> #include "probe.h"
> #include "view.h"
>
> namespace fg::service {
> namespace {
>
> using Request = httplib::Request;
> using Response = httplib::Response;
>
> constexpr std::size_t kMostModels = 16;
> constexpr std::size_t kMostJobs = 64;
> constexpr std::size_t kMostProbes = 100'000;
> constexpr std::uint64_t kMostSlicePoints = 1'000'000;
> constexpr std::size_t kMostMapTriangles = 400'000;
> constexpr double kMostPixels = 1'048'576.0;  // of one picture of plan A
> // Cuts and maps are for looking: the GPU may answer, this far off at most. Each point has its own
> // bound with it.
> constexpr double kLookWithin = 0.001;
>
> // A request that cannot be done, and the status that says so.
> struct Refused : std::runtime_error {
>   Refused(int status_, const std::string& why) : std::runtime_error(why), status(status_) {}
>   int status;
> };
>
> std::string new_key() {
>   std::random_device device;
>   std::uniform_int_distribution<int> digit(0, 15);
>   std::string key;
>   for (int i = 0; i < 64; ++i) key += "0123456789abcdef"[digit(device)];
>   return key;
> }
>
> // Takes as long for a key that is almost right as for one that is not.
> bool same(std::string_view a, std::string_view b) {
>   int off = a.size() == b.size() ? 0 : 1;
>   for (std::size_t i = 0; i < a.size() && i < b.size(); ++i) off |= a[i] ^ b[i];
>   return off == 0;
> }
>
> // The value of one cookie of a Cookie header.
> std::string_view cookie(std::string_view header, std::string_view name) {
>   while (!header.empty()) {
>     const std::size_t end = std::min(header.find(';'), header.size());
>     std::string_view one = header.substr(0, end);
>     while (!one.empty() && one.front() == ' ') one.remove_prefix(1);
>     if (one.size() > name.size() && one.substr(0, name.size()) == name && one[name.size()] == '=') {
>       return one.substr(name.size() + 1);
>     }
>     header.remove_prefix(std::min(end + 1, header.size()));
>   }
>   return {};
> }
>
> JsonValue body_of(const Request& q) {
>   JsonValue v;
>   JsonError e;
>   if (!parse_json(q.body, v, e)) throw Refused(400, "the request is not JSON: " + e.message);
>   if (v.type != JsonValue::Type::Object) throw Refused(400, "the request is not a JSON object");
>   return v;
> }
> double number(const JsonValue* v, const char* what) {
>   if (v == nullptr || v->type != JsonValue::Type::Number || !std::isfinite(v->number)) {
>     throw Refused(400, std::string(what) + " is not a number");
>   }
>   return v->number;
> }
> Vec3 vec(const JsonValue* v, const char* what) {
>   if (v == nullptr || v->type != JsonValue::Type::Array || v->items.size() != 3) {
>     throw Refused(400, std::string(what) + " is not three numbers");
>   }
>   return {number(&v->items[0], what), number(&v->items[1], what), number(&v->items[2], what)};
> }
> void put(JsonWriter& w, const Vec3& v) {
>   w.begin_array(true).exact(v.x).exact(v.y).exact(v.z).end_array();
> }
> std::string id_json(std::uint64_t id) { return "{\"id\":" + std::to_string(id) + "}"; }
>
> struct Model {
>   std::uint64_t id = 0;
>   std::string name;
>   std::uint64_t bytes = 0;
>   std::unique_ptr<api::LoadJob> load;
>   std::mutex mutex;  // for what follows, and for waiting on the job
>   cli::PatchTable table;
>   std::string view;
>   std::uint64_t view_state = 0;  // the state of the document `view` was written on
>   // The model with its edits (fieldgeom/api/document.h). Made when the loaded model is first
>   // asked for. Every request asks the scene the document is on now.
>   std::shared_ptr<api::Document> document;
>   // What the two other ways to a picture keep between requests, each with the scene it is of:
>   // plan A's coarse cells, and plan B's points.
>   std::shared_ptr<const view::Occupancy> occupancy;
>   std::shared_ptr<const api::Scene> occupancy_of;
>   std::shared_ptr<const view::WitnessCache> witnesses;
>   std::shared_ptr<const api::Scene> witnesses_of;
>
>   std::shared_ptr<api::Document> doc() {
>     if (load->progress().state != api::JobState::Succeeded) throw Refused(409, "not loaded");
>     const std::lock_guard<std::mutex> lock(mutex);
>     if (document == nullptr) {
>       load->wait();
>       document = api::Document::open(load->scene());
>     }
>     return document;
>   }
>   std::shared_ptr<const api::Scene> scene() { return doc()->scene(); }
>   // 0 for a model that is not loaded yet.
>   std::uint64_t state() {
>     if (load->progress().state != api::JobState::Succeeded) return 0;
>     return doc()->state();
>   }
>   std::shared_ptr<const api::Scene> solid() {
>     std::shared_ptr<const api::Scene> s = scene();
>     if (s->program == nullptr) throw Refused(409, "the model has no field: nothing to ask");
>     return s;
>   }
> };
>
> // A job whose result the page fetches.
> struct Work {
>   std::uint64_t id = 0;
>   const char* kind = "";
>   std::shared_ptr<Model> model;
>   std::unique_ptr<api::SurfaceJob> surface;
>   std::unique_ptr<api::EvalJob> eval;        // a cut
>   std::unique_ptr<api::ScanJob> scan;        // a map: a scan against the part
>   std::unique_ptr<api::DirectJob> direct;    // a picture straight from the field (plan A)
>   std::unique_ptr<api::WitnessJob> witness;  // the points on the surface (plan B)
>   std::unique_ptr<api::DfmJob> dfm;          // a question about making the part
>   std::string name;                          // of the file of a map
>   // The state of the model's document the job was started on, and that scene. A result whose
>   // number is not the document's is stale: "dirty, re-check needed" (docs/DECISIONS.md, U50).
>   std::uint64_t made_on = 0;
>   std::shared_ptr<const api::Scene> scene;
>   std::mutex mutex;
>
>   api::Job& job() const {
>     if (surface != nullptr) return *surface;
>     if (scan != nullptr) return *scan;
>     if (direct != nullptr) return *direct;
>     if (witness != nullptr) return *witness;
>     if (dfm != nullptr) return *dfm;
>     return *eval;
>   }
> };
>
> void gpu_json(JsonWriter& w, const api::GpuUse& use) {
>   w.key("gpu").begin_object(true);
>   w.key("used").flag(use.used);
>   w.key("why").text(use.why);
>   w.key("points").count(use.points);
>   w.key("left").count(use.left);
>   w.key("asking").number(use.asking);  // seconds the processor took for them
>   // Why they were left, one reason each.
>   const api::GpuUse::LeftBy& by = use.left_by;
>   w.key("left_by").begin_object(true);
>   for (const auto& [name, v] : {std::pair{"exact", by.exact}, std::pair{"failed", by.failed},
>                                 std::pair{"outside", by.outside}, std::pair{"no_list", by.no_list},
>                                 std::pair{"nothing", by.nothing}, std::pair{"dark", by.dark},
>                                 std::pair{"unknown", by.unknown}, std::pair{"box", by.box},
>                                 std::pair{"trim", by.trim}, std::pair{"side", by.side},
>                                 std::pair{"together", by.together}, std::pair{"wide", by.wide}}) {
>     w.key(name).count(v);
>   }
>   w.end_object();
>   w.key("groups").count(use.groups);
>   w.key("needed").count(use.needed);  // left to the processor for memory: bytes, at least
>   w.end_object();
> }
>
> // The samples of a cut or a map.
> void add_samples(Pack& pack, std::span<const eval::Sample> samples, Model& model) {
>   std::vector<double> value;
>   std::vector<float> bound;
>   std::vector<std::uint32_t> patch;
>   std::vector<std::uint8_t> status;
>   {
>     const std::lock_guard<std::mutex> lock(model.mutex);
>     for (const eval::Sample& s : samples) {
>       value.push_back(s.value);
>       bound.push_back(up(s.error_bound));
>       patch.push_back(model.table.index(s.patch));
>       status.push_back(static_cast<std::uint8_t>(s.status));
>     }
>   }
>   pack.add<double>("value", "f64", value);
>   pack.add<float>("bound", "f32", bound);
>   pack.add<std::uint32_t>("patch", "u32", patch);
>   pack.add<std::uint8_t>("status", "u8", status);
> }
>
> std::vector<float> singles(std::span<const Vec3> points) {
>   std::vector<float> out;
>   out.reserve(3 * points.size());
>   for (const Vec3& p : points) {
>     for (const double v : {p.x, p.y, p.z}) out.push_back(static_cast<float>(v));
>   }
>   return out;
> }
>
> std::string surface_pack(const mesh::Surface& s, const api::GpuUse& use, Model& model) {
>   Pack pack;
>   std::vector<std::int8_t> normals;
>   for (const Vec3& n : s.normals) {
>     // Four bytes each, the last one empty: enough for light and shadow.
>     for (const double v : {n.x, n.y, n.z, 0.0}) {
>       normals.push_back(static_cast<std::int8_t>(std::lround(127.0 * v)));
>     }
>   }
>   std::vector<std::uint32_t> patch;
>   {
>     const std::lock_guard<std::mutex> lock(model.mutex);
>     for (const std::uint32_t p : s.patch) patch.push_back(model.table.index(s.patches[p]));
>   }
>   pack.add<float>("points", "f32", singles(s.points));
>   pack.add<std::int8_t>("normals", "i8", normals);
>   pack.add<std::uint32_t>("patch", "u32", patch);
>   pack.add<std::uint32_t>("triangles", "u32", s.triangles);
>   JsonWriter w;
>   w.begin_object();
>   w.key("note").text(s.note);
>   w.key("tolerance").number(s.tolerance);
>   w.key("smallest_cell").number(s.smallest_cell);
>   w.key("probed").count(s.probed);
>   w.key("farthest").number(s.farthest);
>   w.key("no_bound").count(s.no_bound);
>   w.key("open").count(s.open);
>   w.key("suspect").count(s.suspect);
>   w.key("limited").flag(s.limited);
>   gpu_json(w, use);
>   // Where the drawing's time went, seconds.
>   const mesh::SurfaceTimes& t = s.times;
>   w.key("times").begin_object(true);
>   w.key("rounds").count(static_cast<std::uint64_t>(t.rounds));
>   for (const auto& [name, v] :
>        {std::pair{"grow", t.grow}, std::pair{"crossings", t.crossings},
>         std::pair{"corners", t.corners}, std::pair{"triangles", t.triangles},
>         std::pair{"check", t.check}, std::pair{"write", t.write}, std::pair{"field", t.field}}) {
>     w.key(name).number(v);
>   }
>   w.end_object();
>   w.end_object();
>   return pack.take(w.take());
> }
>
> std::string slice_pack(std::span<const eval::Sample> samples, const api::GpuUse& use,
>                        Model& model) {
>   Pack pack;
>   add_samples(pack, samples, model);
>   JsonWriter w;
>   w.begin_object();
>   gpu_json(w, use);
>   w.end_object();
>   return pack.take(w.take());
> }
>
> std::string map_pack(const Work& work, std::span<const eval::Sample> samples) {
>   const io::TriangleMesh& mesh = work.scan->mesh();
>   Pack pack;
>   pack.add<float>("points", "f32", singles(mesh.points));
>   pack.add<std::uint32_t>("triangles", "u32", mesh.triangles);
>   add_samples(pack, samples, *work.model);
>   // The worst place among those with a bound that says something.
>   std::size_t worst = samples.size();
>   std::uint64_t unknown = 0;
>   for (std::size_t i = 0; i < samples.size(); ++i) {
>     if (!(samples[i].error_bound <= 10.0 * kLookWithin)) {
>       ++unknown;
>     } else if (worst == samples.size() ||
>                std::abs(samples[i].value) > std::abs(samples[worst].value)) {
>       worst = i;
>     }
>   }
>   JsonWriter w;
>   w.begin_object();
>   w.key("name").text(work.name);
>   w.key("unknown").count(unknown);
>   if (worst < samples.size()) {
>     w.key("worst").number(samples[worst].value);
>     w.key("worst_bound").number(samples[worst].error_bound);
>     w.key("worst_at");
>     put(w, mesh.points[worst]);
>   }
>   gpu_json(w, work.scan->gpu());
>   // The read-out by status, and how much of each face of the part the scan shows
>   // (docs/specs/PHASE_1_5.md, #9): the engine's own answer, as `fg` and Python give it.
>   w.key("scan");
>   api::write_json(work.scan->report(), w);
>   // The faces of that list as the page numbers them, in the same order.
>   w.key("scan_faces").begin_array(true);
>   {
>     const std::lock_guard<std::mutex> lock(work.model->mutex);
>     for (const scan::FaceCover& f : work.scan->report().coverage.faces) {
>       w.count(work.model->table.index(f.face));
>     }
>   }
>   w.end_array();
>   w.key("made_on").count(work.made_on);
>   w.end_object();
>   return pack.take(w.take());
> }
>
> // A picture of plan A: for every pixel how far along its ray the surface is, how sure that is,
> // the normal there and the face.
> std::string direct_pack(const Work& work) {
>   const view::DirectView& v = work.direct->view();
>   Pack pack;
>   std::vector<std::uint8_t> hit;
>   std::vector<float> t;
>   std::vector<float> within;
>   std::vector<std::int8_t> normals;
>   std::vector<std::uint32_t> patch;
>   hit.reserve(v.hit.size());
>   for (std::size_t i = 0; i < v.hit.size(); ++i) {
>     hit.push_back(static_cast<std::uint8_t>(v.hit[i]));
>     t.push_back(static_cast<float>(v.t[i]));
>     within.push_back(up(v.within[i]));
>     for (const double c : {v.normal[i].x, v.normal[i].y, v.normal[i].z, 0.0}) {
>       normals.push_back(static_cast<std::int8_t>(std::lround(127.0 * c)));
>     }
>   }
>   {
>     const std::lock_guard<std::mutex> lock(work.model->mutex);
>     for (const std::uint32_t p : v.patch) {
>       patch.push_back(p == view::kNoPatch ? 0U : work.model->table.index(v.patches[p]));
>     }
>   }
>   // 0 none, 1 certified, 2 not proven, 3 open, 4 on the cut
>   pack.add<std::uint8_t>("hit", "u8", hit);
>   pack.add<float>("t", "f32", t);
>   pack.add<float>("within", "f32", within);
>   pack.add<std::int8_t>("normals", "i8", normals);
>   pack.add<std::uint32_t>("patch", "u32", patch);  // 0: none
>   std::uint64_t by_kind[5] = {0, 0, 0, 0, 0};
>   for (const view::Hit h : v.hit) ++by_kind[static_cast<std::size_t>(h)];
>   JsonWriter w;
>   w.begin_object();
>   w.key("path").text(api::to_string(api::SurfacePath::Direct));
>   w.key("note").text(v.note);
>   w.key("width").count(v.width);
>   w.key("rows").count(v.rows);
>   w.key("tolerance").number(v.tolerance);
>   w.key("none").count(by_kind[0]);
>   w.key("certified").count(by_kind[1]);
>   w.key("not_proven").count(by_kind[2]);
>   w.key("open").count(by_kind[3]);
>   w.key("on_cut").count(by_kind[4]);
>   w.key("away").count(v.away);
>   w.key("skipped").count(v.skipped);
>   w.key("cleared").count(v.cleared);
>   w.key("by_spans").count(v.by_spans);
>   w.key("by_steps").count(v.by_steps);
>   w.key("asked").count(v.asked);
>   w.key("rounds").count(v.rounds);
>   w.key("spans_used").flag(v.spans_used);
>   w.key("seconds_cells").number(work.direct->seconds_cells());
>   w.key("seconds_rays").number(work.direct->seconds_rays());
>   gpu_json(w, work.direct->gpu());
>   w.key("made_on").count(work.made_on);
>   w.end_object();
>   return pack.take(w.take());
> }
>
> // The points of plan B: where, the normal, the face, how near the surface is, and how sure.
> std::string witness_pack(const Work& work) {
>   const std::shared_ptr<const view::WitnessCache> cache = work.witness->cache();
>   Pack pack;
>   std::vector<Vec3> points;
>   std::vector<std::int8_t> normals;
>   std::vector<std::uint32_t> patch;
>   std::vector<float> bound;
>   std::vector<float> footprint;
>   std::vector<std::uint8_t> status;
>   // The ends of each piece, two to a point: which way (four numbers each, the last one nothing)
>   // and how far. An end that does not count is all zeros.
>   std::vector<std::int8_t> ends;
>   std::vector<float> ends_at;
>   std::uint64_t ended = 0;
>   std::uint64_t by_status[3] = {0, 0, 0};
>   {
>     const std::lock_guard<std::mutex> lock(work.model->mutex);
>     for (const view::Witness& p : cache->points) {
>       points.push_back(p.point);
>       for (const double c : {p.normal.x, p.normal.y, p.normal.z, 0.0}) {
>         normals.push_back(static_cast<std::int8_t>(std::lround(127.0 * c)));
>       }
>       patch.push_back(work.model->table.index(p.patch));
>       bound.push_back(up(p.bound));
>       footprint.push_back(up(p.footprint));
>       status.push_back(static_cast<std::uint8_t>(p.status));
>       ++by_status[static_cast<std::size_t>(p.status)];
>       ended += p.ended > 0;
>       for (std::uint8_t n = 0; n < 2; ++n) {
>         const view::End e = n < p.ended ? p.ends[n] : view::End{};
>         for (const double c : {e.along.x, e.along.y, e.along.z, 0.0}) {
>           ends.push_back(static_cast<std::int8_t>(std::lround(127.0 * c)));
>         }
>         ends_at.push_back(static_cast<float>(e.at));
>       }
>     }
>   }
>   pack.add<float>("points", "f32", singles(points));
>   pack.add<std::int8_t>("normals", "i8", normals);
>   pack.add<std::uint32_t>("patch", "u32", patch);
>   pack.add<float>("bound", "f32", bound);
>   pack.add<float>("footprint", "f32", footprint);
>   pack.add<std::uint8_t>("status", "u8", status);
>   pack.add<std::int8_t>("ends", "i8", ends);
>   pack.add<float>("ends_at", "f32", ends_at);
>   const view::Refilled& did = work.witness->refilled();
>   JsonWriter w;
>   w.begin_object();
>   w.key("path").text(api::to_string(api::SurfacePath::Witnesses));
>   w.key("note").text(cache->note);
>   w.key("spacing").number(cache->cells.size);
>   w.key("tolerance").number(cache->tolerance);
>   w.key("cells").count(cache->cells.cells.size());
>   w.key("open").count(cache->open.size());
>   w.key("certified").count(by_status[0]);
>   w.key("bound_only").count(by_status[1]);
>   w.key("unknown").count(by_status[2]);
>   w.key("ended").count(ended);  // points whose piece ends at an edge of its face
>   w.key("asked").count(cache->asked);
>   // What a refill after an edit did. refilled false: the cache was made from nothing.
>   w.key("refilled").flag(did.done);
>   w.key("refilled_cells").count(did.cells);
>   w.key("dropped").count(did.dropped);
>   w.key("made").count(did.made);
>   w.key("dirty").begin_array();
>   for (const Box3& box : work.witness->dirty()) {
>     w.begin_array(true);
>     put(w, box.lo);
>     put(w, box.hi);
>     w.end_array();
>   }
>   w.end_array();
>   w.key("seconds").number(work.witness->seconds());
>   gpu_json(w, work.witness->gpu());
>   w.key("made_on").count(work.made_on);
>   w.end_object();
>   return pack.take(w.take());
> }
>
> // The answer of a check: the engine's own JSON, with the faces it names as the page numbers
> // them and the state it was made on.
> std::string dfm_pack(const Work& work) {
>   const api::DfmReport& report = work.dfm->report();
>   std::vector<std::uint32_t> patch;
>   {
>     const std::lock_guard<std::mutex> lock(work.model->mutex);
>     for (const PatchId& p : api::faces_of(report)) patch.push_back(work.model->table.index(p));
>   }
>   Pack pack;
>   pack.add<std::uint32_t>("patch", "u32", patch);
>   JsonWriter answer;
>   api::write_json(report, answer);
>   return pack.take("{\"made_on\":" + std::to_string(work.made_on) + ",\"dfm\":" + answer.take() +
>                    "}");
> }
>
> std::string view_json(const api::Scene& scene) {
>   const io::ModelExtent extent = io::measure(scene.import);
>   const bool design = scene.import.file.format == "fieldgeom shape";
>   cli::ViewStats stats;
>   const std::string out = "{\"report\":" + io::report_json(scene.import, extent) +
>                           ",\"outline\":" + cli::view_model_json(scene.import, extent, stats);
>   JsonWriter w;
>   w.begin_object();
>   w.key("solid").flag(scene.program != nullptr);
>   w.key("design").flag(design);
>   if (scene.program != nullptr && std::isfinite(norm(scene.program->bounds.hi)) &&
>       std::isfinite(norm(scene.program->bounds.lo))) {
>     w.key("box").begin_array();
>     put(w, scene.program->bounds.lo);
>     put(w, scene.program->bounds.hi);
>     w.end_array();
>   }
>   if (design && scene.program != nullptr) {
>     const graph::Fingerprint print = graph::fingerprint(scene.graph, scene.root);
>     w.key("fingerprint").begin_object();
>     w.key("code").text(print.code);
>     w.key("complete").flag(print.complete);
>     w.key("missing").text(print.missing);
>     w.key("equation").text(print.formula);
>     w.end_object();
>   }
>   // The loosest seams of the file, loosest first (plans/VIEWER_FIXES.md, item 5): the edge, the
>   // faces that meet there, and the gap. Each as the file numbers it.
>   struct Loose {
>     std::size_t part;
>     const brep::Seam* seam;
>   };
>   std::vector<Loose> loose;
>   for (std::size_t p = 0; p < scene.import.parts.size(); ++p) {
>     for (const brep::SolidCheck& solid : scene.import.parts[p].check.solids) {
>       for (const brep::Seam& seam : solid.loosest) loose.push_back({p, &seam});
>     }
>   }
>   std::stable_sort(loose.begin(), loose.end(),
>                    [](const Loose& a, const Loose& b) { return a.seam->gap > b.seam->gap; });
>   loose.resize(std::min(loose.size(), brep::kLoosestSeams));
>   w.key("seams").begin_array();
>   for (const Loose& l : loose) {
>     const brep::Model& model = scene.import.parts[l.part].model;
>     w.begin_object(true);
>     w.key("part").count(l.part);
>     w.key("edge").count(model.edges[l.seam->edge].source.entity_id);
>     w.key("faces").begin_array(true);
>     for (const std::uint32_t f : l.seam->faces) {
>       if (f < model.faces.size()) w.count(model.faces[f].source.entity_id);
>     }
>     w.end_array();
>     w.key("gap").number(l.seam->gap);
>     w.end_object();
>   }
>   w.end_array();
>   w.key("diagnostics").begin_array();
>   for (const Diagnostic& d : scene.diagnostics.items()) {
>     w.begin_object();
>     w.key("severity").text(to_string(d.severity));
>     w.key("code").text(d.code);
>     w.key("id").count(d.entity_id);
>     w.key("message").text(d.message);
>     w.key("effect").text(d.effect);
>     w.end_object();
>   }
>   w.end_array();
>   w.end_object();
>   return out + ",\"field\":" + w.take() + "}";
> }
>
> }  // namespace
>
> struct Service::Impl {
>   explicit Impl(const Config& c) : config(c), key(new_key()) {
>     api::EngineConfig e;
>     e.threads = std::max(1U, c.threads);
>     e.gpu = c.gpu;
>     e.gpu_memory = c.gpu_memory;
>     e.overlap_check = c.overlap_check;
>     engine = api::Engine::create(e);
>     routes();
>   }
>
>   // ------------------------------------------------------------------ who may ask
>   static bool refuse(Response& r) {
>     r.status = 403;
>     r.set_header("Connection", "close");  // what else was sent is not read
>     r.set_content("{\"error\":\"open the viewer with its start link\"}", "application/json");
>     return true;
>   }
>   // True: the answer is ready.
>   bool guard(const Request& q, Response& r) const {
>     const std::string at = ":" + std::to_string(port);
>     const std::string host = q.get_header_value("Host");
>     const bool there = !config.listen.empty() && host == config.listen + at;  // --listen
>     if (host != "127.0.0.1" + at && host != "localhost" + at && !there) return refuse(r);
>     if (q.has_header("Origin") && q.get_header_value("Origin") != "http://" + host) {
>       return refuse(r);
>     }
>     const std::string name = "fg_key_" + std::to_string(port);
>     if (q.method == "GET" && q.path == "/" && q.has_param("key")) {
>       if (!same(q.get_param_value("key"), key)) return refuse(r);
>       r.set_header("Set-Cookie", name + "=" + key + "; Path=/; HttpOnly; SameSite=Strict");
>       r.set_redirect("/", 303);
>       return true;
>     }
>     const std::string header = q.get_header_value("X-FG-Key");
>     const std::string cookies = q.get_header_value("Cookie");
>     if (same(header, key) || same(cookie(cookies, name), key)) return false;
>     return refuse(r);
>   }
>
>   // ------------------------------------------------------------------ models and jobs
>   template <typename T>
>   std::shared_ptr<T> find(const std::map<std::uint64_t, std::shared_ptr<T>>& in, const Request& q) {
>     const std::string text = q.matches[1];
>     std::uint64_t id = 0;
>     std::from_chars(text.data(), text.data() + text.size(), id);
>     const std::lock_guard<std::mutex> lock(mutex);
>     const auto it = in.find(id);
>     if (it == in.end()) throw Refused(404, "there is no such model or job");
>     return it->second;
>   }
>
>   std::string add(std::shared_ptr<Work> work) {
>     const std::lock_guard<std::mutex> lock(mutex);
>     if (models.find(work->model->id) == models.end()) throw Refused(404, "the model was closed");
>     if (works.size() >= kMostJobs) throw Refused(429, "too many jobs are open");
>     work->id = next++;
>     const std::uint64_t id = work->id;
>     works.emplace(id, std::move(work));
>     return id_json(id);
>   }
>
>   std::string state() {
>     const std::lock_guard<std::mutex> lock(mutex);
>     JsonWriter w;
>     const auto progress = [&](const api::Job& job) {
>       const api::JobProgress p = job.progress();
>       w.key("state").text(api::to_string(p.state));
>       w.key("stage").text(p.stage);
>       w.key("fraction").number(p.fraction);
>       w.key("failure").text(p.state == api::JobState::Failed ? job.failure() : "");
>       w.end_object();
>     };
>     w.begin_object();
>     w.key("models").begin_array();
>     for (const auto& [id, m] : models) {
>       w.begin_object(true);
>       w.key("id").count(id);
>       w.key("name").text(m->name);
>       w.key("bytes").count(m->bytes);
>       // Goes up with every edit, undo and redo. A result made on another number is stale.
>       w.key("change").count(m->state());
>       progress(*m->load);
>     }
>     w.end_array();
>     w.key("jobs").begin_array();
>     for (const auto& [id, work] : works) {
>       w.begin_object(true);
>       w.key("id").count(id);
>       w.key("model").count(work->model->id);
>       w.key("kind").text(work->kind);
>       if (work->surface != nullptr) {  // pictures shown while it draws
>         std::uint64_t pictures = 0;
>         work->surface->picture(&pictures);
>         w.key("pictures").count(pictures);
>       }
>       // Never hidden and never run again by itself: the page marks it "re-check needed".
>       w.key("made_on").count(work->made_on);
>       w.key("stale").flag(work->made_on != work->model->state());
>       progress(work->job());
>     }
>     w.end_array();
>     // What the bricks of the open files take of what they may.
>     const api::MemoryUse m = engine->memory();
>     w.key("memory").begin_object(true);
>     w.key("used").count(m.used);
>     w.key("allowed").count(m.allowed);
>     w.key("from").text(m.from);
>     w.end_object();
>     w.end_object();
>     return w.take();
>   }
>
>   std::string open(const Request& q) {
>     auto m = std::make_shared<Model>();
>     m->name = std::string(io::base_name(q.get_param_value("name")));  // a label, never a path
>     if (m->name.empty()) m->name = "model";
>     m->bytes = q.body.size();
>     const std::lock_guard<std::mutex> lock(mutex);
>     if (models.size() >= kMostModels) throw Refused(429, "too many models are open: close one");
>     m->load = engine->load(std::make_unique<io::MemorySource>(m->name, q.body));
>     m->id = next++;
>     models.emplace(m->id, m);
>     return id_json(m->id);
>   }
>
>   void close(const std::shared_ptr<Model>& m) {
>     std::vector<std::shared_ptr<Work>> ending;
>     {
>       const std::lock_guard<std::mutex> lock(mutex);
>       models.erase(m->id);
>       for (auto it = works.begin(); it != works.end();) {
>         if (it->second->model != m) {
>           ++it;
>           continue;
>         }
>         ending.push_back(it->second);
>         it = works.erase(it);
>       }
>     }
>     for (const auto& work : ending) work->job().cancel();
>     m->load->cancel();
>     // Its bricks leave the card. A load that did not finish has no scene.
>     if (m->load->wait() == api::JobState::Succeeded) {
>       engine->forget(m->load->scene());
>       engine->forget(m->scene());
>     }
>   }
>
>   // ------------------------------------------------------------------ questions
>   static std::string view(Model& m) {
>     const api::Document::Now now = m.doc()->now();
>     const std::lock_guard<std::mutex> lock(m.mutex);
>     if (m.view.empty() || m.view_state != now.state) {
>       m.view = view_json(*now.scene);
>       m.view_state = now.state;
>     }
>     return m.view;
>   }
>
>   // ------------------------------------------------------------------ the document
>   // What the model is as a design, and where its history stands: the answer of `fg features
>   // --json` for the scene the document is on, with the row of steps round it.
>   static std::string document(Model& m) {
>     const std::shared_ptr<api::Document> doc = m.doc();
>     const api::Document::Now now = doc->now();
>     JsonWriter w;
>     w.begin_object();
>     w.key("state").count(now.state);
>     w.key("at").count(doc->at());
>     w.key("size").count(doc->size());
>     w.key("design").flag(doc->design());
>     w.key("labels").begin_array();
>     for (std::size_t i = 0; i < doc->size(); ++i) w.text(doc->label(i));
>     w.end_array();
>     w.end_object();
>     std::string features;
>     cli::features_json(now.scene, doc, features);
>     return "{\"history\":" + w.take() + ",\"features\":" + features + "}";
>   }
>
>   // After a step of the document: where it stands, and how long the step took. The scene that
>   // was left gives its bricks back. Nothing is read from disk and the model keeps its number.
>   std::string stepped(Model& m, const std::shared_ptr<const api::Scene>& before,
>                       std::chrono::steady_clock::time_point start) {
>     const double seconds =
>         std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
>     const std::shared_ptr<api::Document> doc = m.doc();
>     const api::Document::Now now = doc->now();
>     if (now.scene != before) engine->forget(before);
>     JsonWriter w;
>     w.begin_object(true);
>     w.key("state").count(now.state);
>     w.key("at").count(doc->at());
>     w.key("size").count(doc->size());
>     w.key("seconds").number(seconds);
>     w.end_object();
>     return w.take();
>   }
>
>   // A design: other values for its named parameters, in place.
>   std::string set(Model& m, const Request& q) {
>     const std::shared_ptr<api::Document> doc = m.doc();
>     const JsonValue in = body_of(q);
>     const JsonValue* sizes = in.get("sizes");
>     if (sizes == nullptr || sizes->type != JsonValue::Type::Object || sizes->members.empty()) {
>       throw Refused(400, "sizes is not an object of parameter names and numbers");
>     }
>     std::vector<api::NewSize> list;
>     for (const JsonMember& member : sizes->members) {
>       list.push_back({member.first, number(&member.second, member.first.c_str())});
>     }
>     const std::shared_ptr<const api::Scene> before = doc->scene();
>     const auto start = std::chrono::steady_clock::now();
>     std::string why;
>     if (!doc->set(list, why)) throw Refused(409, why);
>     return stepped(m, before, start);
>   }
>
>   // An import: a new size, a new place or the removal of one recognised round feature.
>   std::string edit(Model& m, const Request& q) {
>     const std::shared_ptr<api::Document> doc = m.doc();
>     const JsonValue in = body_of(q);
>     const auto whole = [&](const char* name) {
>       const double v = number(in.get(name), name);
>       if (v < 0.0 || v > 4e9 || v != std::floor(v)) {
>         throw Refused(400, std::string(name) + " is not a number of the list");
>       }
>       return static_cast<std::uint32_t>(v);
>     };
>     const JsonValue* op = in.get("op");
>     feature::RoundEdit asked;
>     if (op != nullptr && op->type == JsonValue::Type::String && op->text == "resize") {
>       asked.op = feature::EditOp::Resize;
>       asked.radius = number(in.get("radius"), "radius");
>     } else if (op != nullptr && op->type == JsonValue::Type::String && op->text == "move") {
>       asked.op = feature::EditOp::Move;
>       asked.by = vec(in.get("by"), "by");
>     } else if (op != nullptr && op->type == JsonValue::Type::String && op->text == "remove") {
>       asked.op = feature::EditOp::Remove;
>     } else {
>       throw Refused(400, "op is not resize, move or remove");
>     }
>     const std::uint32_t solid = whole("solid");
>     const std::uint32_t index = whole("index");
>     const std::shared_ptr<const api::Scene> before = doc->scene();
>     const auto start = std::chrono::steady_clock::now();
>     std::string why;
>     if (!doc->edit(solid, index, asked, why)) throw Refused(409, why);
>     return stepped(m, before, start);
>   }
>
>   std::string undo(Model& m, bool back) {
>     const std::shared_ptr<api::Document> doc = m.doc();
>     const std::shared_ptr<const api::Scene> before = doc->scene();
>     const auto start = std::chrono::steady_clock::now();
>     if (!(back ? doc->undo() : doc->redo())) {
>       throw Refused(409, back ? "there is nothing to undo" : "there is nothing to redo");
>     }
>     return stepped(m, before, start);
>   }
>
>   // The 64-bit record of a face that results name: every part of it, the placement it stands
>   // for, and the feature that owns the face.
>   static std::string record(Model& m, const Request& q) {
>     const std::shared_ptr<const api::Scene> scene = m.solid();
>     std::size_t number = 0;
>     const std::string text = q.get_param_value("patch");
>     const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), number);
>     if (error != std::errc{} || end != text.data() + text.size() || number == 0) {
>       throw Refused(400, "patch is not the number of a face");
>     }
>     eval::PatchId patch;
>     {
>       const std::lock_guard<std::mutex> lock(m.mutex);
>       if (number > m.table.list().size()) throw Refused(404, "no result has named that face yet");
>       patch = m.table.list()[number - 1];
>     }
>     JsonWriter w;
>     w.begin_object();
>     w.key("record").text(to_text(patch));  // 16 hexadecimal digits: all 64 bits
>     w.key("node").count(patch.node());
>     w.key("face").count(patch.face());
>     w.key("placement").count(patch.instance());
>     w.key("path").begin_array(true);
>     if (patch.instance() < scene->program->instances.size()) {
>       for (const graph::NodeId id : scene->program->instances[patch.instance()].path) {
>         w.count(id.v);
>       }
>     }
>     w.end_array();
>     const graph::Owner owner =
>         graph::owner_of(scene->features, scene->graph, {graph::NodeId{patch.node()}, patch.face()});
>     const graph::Feature* feature = scene->features.find(owner.feature);
>     w.key("feature");
>     if (feature == nullptr) {
>       w.null();
>     } else {
>       w.begin_object(true);
>       w.key("id").count(feature->id.v);
>       w.key("name").text(feature->name);
>       w.key("kind").text(feature->kind);
>       w.key("role").text(owner.role);
>       w.key("number").count(owner.number);
>       w.end_object();
>     }
>     w.key("is");
>     cli::patch_json(*scene, patch, w);
>     w.end_object();
>     return w.take();
>   }
>
>   // The lines `fg fingerprint --check` prints for the model: its code, and whether the code
>   // holds when the part is moved and turned.
>   static std::string fingerprint(Model& m) {
>     const std::shared_ptr<api::Document> doc = m.doc();
>     const api::Document::Now now = doc->now();
>     if (now.scene->program == nullptr && now.scene->solids.empty()) {
>       throw Refused(409, "the model has no solid: there is nothing to give a code");
>     }
>     std::string lines;
>     const int code = cli::fingerprint_lines(*now.scene, false, true, lines);
>     JsonWriter w;
>     w.begin_object();
>     w.key("state").count(now.state);
>     w.key("lines").text(lines);
>     w.key("holds").flag(code != 1);
>     w.key("complete").flag(code == 0);
>     // The code of an import is that of the solid as it was read: edits made here are not in it.
>     w.key("edits_left_out").flag(!doc->design() && doc->at() != 0);
>     w.end_object();
>     return w.take();
>   }
>
>   static std::string curvature(Model& m, const Request& q) {
>     const std::shared_ptr<const api::Scene> scene = m.solid();
>     const JsonValue in = body_of(q);
>     JsonWriter w;
>     api::write_json(api::curvature(*scene, vec(in.get("point"), "point")), w);
>     return w.take();
>   }
>
>   static std::string patches(Model& m, const Request& q) {
>     const std::shared_ptr<const api::Scene> scene = m.solid();
>     std::size_t from = 1;
>     const std::string text = q.get_param_value("from");
>     std::from_chars(text.data(), text.data() + text.size(), from);
>     std::vector<eval::PatchId> list;
>     {
>       const std::lock_guard<std::mutex> lock(m.mutex);
>       list = m.table.list();
>     }
>     JsonWriter w;
>     w.begin_object();
>     w.key("patches").begin_array();
>     for (std::size_t i = std::max<std::size_t>(from, 1); i <= list.size(); ++i) {
>       cli::patch_json(*scene, list[i - 1], w);
>     }
>     w.end_array();
>     w.end_object();
>     return w.take();
>   }
>
>   // The numbers of a face that results name, by its number there (plans/VIEWER_FIXES.md, item 10).
>   static std::string face(Model& m, const Request& q) {
>     const std::shared_ptr<const api::Scene> scene = m.solid();
>     std::size_t number = 0;
>     const std::string text = q.get_param_value("patch");
>     const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), number);
>     if (error != std::errc{} || end != text.data() + text.size() || number == 0) {
>       throw Refused(400, "patch is not the number of a face");
>     }
>     eval::PatchId patch;
>     {
>       const std::lock_guard<std::mutex> lock(m.mutex);
>       if (number > m.table.list().size()) throw Refused(404, "no result has named that face yet");
>       patch = m.table.list()[number - 1];
>     }
>     JsonWriter w;
>     if (!face_json(*scene, patch, w) && !design_face_json(*scene, patch, w)) {
>       throw Refused(404, "that face is not a face of the file or of a shape of the design");
>     }
>     return w.take();
>   }
>
>   std::string probe(Model& m, const Request& q) {
>     const std::shared_ptr<const api::Scene> scene = m.solid();
>     const JsonValue in = body_of(q);
>     const JsonValue* list = in.get("points");
>     if (list == nullptr || list->type != JsonValue::Type::Array || list->items.empty() ||
>         list->items.size() > kMostProbes) {
>       throw Refused(400, "points is not a list of 1 to 100000 points");
>     }
>     std::vector<Vec3> points;
>     for (const JsonValue& p : list->items) points.push_back(vec(&p, "a point"));
>     const auto job = engine->evaluate(scene, points);
>     if (job->wait() != api::JobState::Succeeded) throw Refused(500, job->failure());
>     std::optional<query::Closest> closest;
>     if (points.size() == 1) closest = query::closest_point(*scene->field(), points[0]);
>     JsonWriter w;
>     w.begin_object();
>     w.key("points").begin_array();
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       cli::sample_json(*scene, points[i], job->samples()[i], closest, w);
>     }
>     w.end_array();
>     w.end_object();
>     return w.take();
>   }
>
>   static std::string pick(Model& m, const Request& q) {
>     const std::shared_ptr<const api::Scene> scene = m.solid();
>     const JsonValue in = body_of(q);
>     const Vec3 origin = vec(in.get("origin"), "origin");
>     const Vec3 way = vec(in.get("direction"), "direction");
>     const double length = norm(way);
>     if (!(length > 0.0) || !std::isfinite(length)) throw Refused(400, "direction has no length");
>     const Vec3 dir = way / length;
>     const std::shared_ptr<const compile::Program> field = scene->field();
>     const Vec3 centre = 0.5 * (field->bounds.lo + field->bounds.hi);
>     double from = 0.0;
>     double to = norm(origin - centre) + norm(field->bounds.hi - field->bounds.lo);
>     if (!std::isfinite(to)) to = 1e6;
>     // The half that is cut away is not there for the ray.
>     if (const JsonValue* keep = in.get("keep"); keep != nullptr) {
>       const Vec3 normal = vec(keep->get("normal"), "the normal of the cut");
>       const double along = dot(normal, dir);
>       const double above = dot(normal, origin - vec(keep->get("point"), "the point of the cut"));
>       if (along > 0.0) {
>         from = std::max(from, -above / along);
>       } else if (along < 0.0) {
>         to = std::min(to, -above / along);
>       } else if (above < 0.0) {
>         to = -1.0;
>       }
>     }
>     query::RayHit hit;
>     if (from <= to) hit = query::ray_cast(*field, origin + from * dir, dir, to - from);
>     const bool cut = hit.started_inside && from > 0.0;
>     JsonWriter w;
>     w.begin_object();
>     w.key("hit").flag(hit.hit);
>     w.key("certain").flag(hit.certain);
>     w.key("cut").flag(cut);  // the click is on the cut face, inside the material
>     if (hit.hit) {
>       std::optional<query::Closest> closest;
>       if (cut) closest = query::closest_point(*field, hit.point);
>       w.key("within").number(hit.within);
>       {
>         const std::lock_guard<std::mutex> lock(m.mutex);
>         w.key("patch").count(m.table.index(hit.sample.patch));
>       }
>       w.key("sample");
>       cli::sample_json(*scene, hit.point, hit.sample, closest, w);
>     }
>     w.end_object();
>     return w.take();
>   }
>
>   // ------------------------------------------------------------------ jobs
>   // A job of this model, stamped with the scene and the state it is started on.
>   static std::shared_ptr<Work> begin(const std::shared_ptr<Model>& m, const char* kind) {
>     const api::Document::Now now = m->doc()->now();
>     if (now.scene->program == nullptr) {
>       throw Refused(409, "the model has no field: nothing to ask");
>     }
>     auto work = std::make_shared<Work>();
>     work->kind = kind;
>     work->model = m;
>     work->scene = now.scene;
>     work->made_on = now.state;
>     return work;
>   }
>
>   // Today's path to a picture: the triangles (api::SurfacePath::Mesh).
>   std::string surface(const std::shared_ptr<Model>& m, const Request& q) {
>     const JsonValue in = body_of(q);
>     mesh::SurfaceOptions options;
>     if (in.get("tolerance") != nullptr)
>       options.tolerance = number(in.get("tolerance"), "tolerance");
>     std::shared_ptr<Work> work = begin(m, "surface");
>     work->surface = engine->surface(work->scene, options);
>     return add(std::move(work));
>   }
>
>   // Plan A: one picture straight from the field (api::SurfacePath::Direct).
>   std::string direct(const std::shared_ptr<Model>& m, const Request& q) {
>     const JsonValue in = body_of(q);
>     const JsonValue* camera = in.get("camera");
>     if (camera == nullptr || camera->type != JsonValue::Type::Object) {
>       throw Refused(400, "camera is not an object");
>     }
>     api::DirectRequest asked;
>     asked.camera.eye = vec(camera->get("eye"), "eye");
>     asked.camera.target = vec(camera->get("target"), "target");
>     if (camera->get("up") != nullptr) asked.camera.up = vec(camera->get("up"), "up");
>     const JsonValue* perspective = camera->get("perspective");
>     asked.camera.perspective = perspective != nullptr && perspective->flag;
>     asked.camera.height = number(camera->get("height"), "height");
>     const double width = number(camera->get("width"), "width");
>     const double rows = number(camera->get("rows"), "rows");
>     if (width < 1.0 || rows < 1.0 || width * rows > kMostPixels || width != std::floor(width) ||
>         rows != std::floor(rows)) {
>       throw Refused(400, "a picture has 1 to 1048576 pixels");
>     }
>     asked.camera.width = static_cast<std::uint32_t>(width);
>     asked.camera.rows = static_cast<std::uint32_t>(rows);
>     if (!view::valid(asked.camera)) throw Refused(400, "the camera describes no picture");
>     if (in.get("tolerance") != nullptr) {
>       asked.options.tolerance = number(in.get("tolerance"), "tolerance");
>     }
>     asked.options.within_mm = kLookWithin;
>     if (const JsonValue* cut = in.get("cut"); cut != nullptr) {
>       if (cut->type != JsonValue::Type::Object) throw Refused(400, "cut is not an object");
>       const Vec3 normal = vec(cut->get("normal"), "normal");
>       const double length = norm(normal);
>       if (!(length > 0.0) || !std::isfinite(length)) throw Refused(400, "the cut has no direction");
>       asked.options.cut =
>           view::CutPlane{normal / length, number(cut->get("offset"), "offset") / length};
>     }
>     std::shared_ptr<Work> work = begin(m, "direct");
>     {
>       // A turn of the camera does not make the coarse cells again.
>       const std::lock_guard<std::mutex> lock(m->mutex);
>       if (m->occupancy_of == work->scene) asked.occupancy = m->occupancy;
>     }
>     work->direct = engine->view_direct(work->scene, std::move(asked));
>     return add(std::move(work));
>   }
>
>   // Plan B: the points on the surface (api::SurfacePath::Witnesses). After an edit the ones the
>   // model has are filled again only where the edit changed something.
>   std::string witnesses(const std::shared_ptr<Model>& m, const Request& q) {
>     const JsonValue in = body_of(q);
>     api::WitnessRequest asked;
>     if (in.get("spacing") != nullptr) {
>       asked.options.spacing = number(in.get("spacing"), "spacing");
>       if (!(asked.options.spacing > 0.0)) throw Refused(400, "spacing is not above 0");
>     }
>     asked.options.within_mm = kLookWithin;
>     std::shared_ptr<Work> work = begin(m, "witnesses");
>     {
>       const std::lock_guard<std::mutex> lock(m->mutex);
>       const bool same_spacing =
>           m->witnesses != nullptr &&
>           (asked.options.spacing == 0.0 || asked.options.spacing == m->witnesses->cells.size);
>       if (same_spacing) {
>         asked.from = m->witnesses;
>         asked.before = m->witnesses_of;
>       }
>     }
>     work->witness = engine->witnesses(work->scene, std::move(asked));
>     return add(std::move(work));
>   }
>
>   // A question about making the part (fieldgeom/api/checks.h).
>   std::string dfm(const std::shared_ptr<Model>& m, const Request& q) {
>     const JsonValue in = body_of(q);
>     api::DfmRequest asked;
>     const JsonValue* check = in.get("check");
>     if (check == nullptr || check->type != JsonValue::Type::String ||
>         !api::dfm_check(check->text, asked.check)) {
>       throw Refused(400, "check is not walls, corners, reach or clearance");
>     }
>     if (in.get("under") != nullptr) asked.under = number(in.get("under"), "under");
>     if (in.get("tool_radius") != nullptr) {
>       asked.tool_radius = number(in.get("tool_radius"), "tool_radius");
>     }
>     if (in.get("spacing") != nullptr) asked.spacing = number(in.get("spacing"), "spacing");
>     if (in.get("tolerance") != nullptr) {
>       asked.clearance.tolerance = number(in.get("tolerance"), "tolerance");
>     }
>     if (in.get("way") != nullptr) {
>       asked.way = vec(in.get("way"), "way");
>       if (!(norm(asked.way) > 0.0)) throw Refused(400, "way has no length");
>     }
>     if (in.get("other") != nullptr) {
>       // Another open model: the second body of a clearance, or what stands in a tool's way.
>       const double id = number(in.get("other"), "other");
>       std::shared_ptr<Model> other;
>       {
>         const std::lock_guard<std::mutex> lock(mutex);
>         const auto it = models.find(static_cast<std::uint64_t>(std::max(0.0, id)));
>         if (it == models.end()) throw Refused(404, "there is no such other model");
>         other = it->second;
>       }
>       asked.other = other->solid();
>     }
>     std::shared_ptr<Work> work = begin(m, "dfm");
>     work->dfm = engine->dfm(work->scene, std::move(asked));
>     return add(std::move(work));
>   }
>
>   std::shared_ptr<Work> look(const std::shared_ptr<Model>& m, const char* kind,
>                              std::vector<Vec3> points) {
>     std::shared_ptr<Work> work = begin(m, kind);
>     eval::EvalOptions options;
>     options.within_mm = kLookWithin;
>     work->eval = engine->evaluate(work->scene, std::move(points), options);
>     return work;
>   }
>
>   std::string slice(const std::shared_ptr<Model>& m, const Request& q) {
>     const JsonValue in = body_of(q);
>     query::SliceRequest s;
>     const Vec3 u = vec(in.get("u"), "u");
>     const Vec3 v = vec(in.get("v"), "v");
>     if (std::abs(norm(u) - 1.0) > 1e-6 || std::abs(norm(v) - 1.0) > 1e-6 ||
>         std::abs(dot(u, v)) > 1e-6) {
>       throw Refused(400, "u and v are not two unit vectors at right angles");
>     }
>     s.plane = Frame3{vec(in.get("origin"), "origin"), u, v, cross(u, v)};
>     s.width = number(in.get("width"), "width");
>     s.height = number(in.get("height"), "height");
>     const double nx = number(in.get("nx"), "nx");
>     const double ny = number(in.get("ny"), "ny");
>     if (!(s.width > 0.0) || !(s.height > 0.0) || nx < 2 || ny < 2 ||
>         nx * ny > static_cast<double>(kMostSlicePoints)) {
>       throw Refused(400, "a cut needs a size, at least 2 points a side and at most a million");
>     }
>     s.nx = static_cast<std::uint32_t>(nx);
>     s.ny = static_cast<std::uint32_t>(ny);
>     return add(look(m, "slice", query::slice_points(s)));
>   }
>
>   std::string deviation(const std::shared_ptr<Model>& m, const Request& q) {
>     io::TriangleMesh mesh;
>     std::string why;
>     if (!io::read_stl(q.body, mesh, why)) throw Refused(400, "the STL was not read: " + why);
>     // Points all over the mesh, not only at its corners: a large flat triangle can hide a hole.
>     Vec3 lo = mesh.points.front();
>     Vec3 hi = lo;
>     for (const Vec3& p : mesh.points) {
>       lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
>       hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
>     }
>     io::refine(mesh, norm(hi - lo) / 100.0, kMostMapTriangles);
>     std::shared_ptr<Work> work = begin(m, "deviation");
>     api::ScanRequest asked;
>     asked.mesh = std::move(mesh);
>     asked.options.within_mm = kLookWithin;
>     // The part is looked at as closely as the scan was refined: no closer.
>     asked.report.spacing = norm(hi - lo) / 100.0;
>     {
>       const std::lock_guard<std::mutex> lock(m->mutex);
>       if (m->witnesses_of == work->scene) asked.points = m->witnesses;
>     }
>     work->scan = engine->scan(work->scene, std::move(asked));
>     work->name = std::string(io::base_name(q.get_param_value("name")));
>     return add(std::move(work));
>   }
>
>   static std::string result(Work& work) {
>     const api::JobProgress p = work.job().progress();
>     if (p.state == api::JobState::Failed) throw Refused(409, work.job().failure());
>     if (p.state != api::JobState::Succeeded) throw Refused(409, "the job is not finished");
>     const std::lock_guard<std::mutex> lock(work.mutex);
>     work.job().wait();
>     if (work.surface != nullptr) {
>       return surface_pack(work.surface->surface(), work.surface->gpu(), *work.model);
>     }
>     Model& m = *work.model;
>     // The points a comparison made for itself are as coarse as the scan: they are not kept
>     // for plan B, which shows finer ones.
>     if (work.scan != nullptr) return map_pack(work, work.scan->samples());
>     if (work.direct != nullptr) {
>       {
>         const std::lock_guard<std::mutex> keep(m.mutex);
>         m.occupancy = work.direct->occupancy();
>         m.occupancy_of = work.scene;
>       }
>       return direct_pack(work);
>     }
>     if (work.witness != nullptr) {
>       {
>         const std::lock_guard<std::mutex> keep(m.mutex);
>         m.witnesses = work.witness->cache();
>         m.witnesses_of = work.scene;
>       }
>       return witness_pack(work);
>     }
>     if (work.dfm != nullptr) return dfm_pack(work);
>     return slice_pack(work.eval->samples(), work.eval->gpu(), *work.model);
>   }
>
>   // The latest picture of a drawing that goes on.
>   static std::string picture(Work& work) {
>     if (work.surface == nullptr) throw Refused(409, "only a drawing has pictures");
>     const std::shared_ptr<const mesh::Surface> shown = work.surface->picture();
>     if (shown == nullptr)
>       throw Refused(409, "there is no picture: none yet, or the drawing is over");
>     return surface_pack(*shown, api::GpuUse{}, *work.model);
>   }
>
>   std::string drop(const std::shared_ptr<Work>& work) {
>     work->job().cancel();
>     const std::lock_guard<std::mutex> lock(mutex);
>     works.erase(work->id);
>     return "{}";
>   }
>
>   // ------------------------------------------------------------------ the table of requests
>   void routes() {
>     server.set_payload_max_length(config.most_bytes);
>     server.new_task_queue = [] { return new httplib::ThreadPool(8); };
>     server.set_default_headers(
>         {{"Content-Security-Policy",
>           "default-src 'none'; script-src 'self'; style-src 'self'; img-src 'self' data: blob:; "
>           "connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'"},
>          {"X-Content-Type-Options", "nosniff"},
>          {"Referrer-Policy", "no-referrer"},
>          {"Cache-Control", "no-store"}});
>     server.set_pre_routing_handler([this](const Request& q, Response& r) {
>       return guard(q, r) ? httplib::Server::HandlerResponse::Handled
>                          : httplib::Server::HandlerResponse::Unhandled;
>     });
>     server.set_exception_handler([](const Request&, Response& r, std::exception_ptr e) {
>       std::string why = "unknown";
>       r.status = 500;
>       try {
>         std::rethrow_exception(e);
>       } catch (const Refused& x) {
>         r.status = x.status;
>         why = x.what();
>       } catch (const std::exception& x) {
>         why = x.what();
>       } catch (...) {
>         why = "something that is not an error was thrown";
>       }
>       r.set_content("{\"error\":" + json_string(why) + "}", "application/json");
>     });
>     const auto json = [](auto answer) {
>       return
>           [answer](const Request& q, Response& r) { r.set_content(answer(q), "application/json"); };
>     };
>     const std::string v1 = "/api/v1/";
>     const std::string model = v1 + "models/(\\d+)";
>     const std::string job = v1 + "jobs/(\\d+)";
>     // Every request is written down as it is registered: Service::requests().
>     const auto note = [this](const char* method, std::string path) {
>       for (std::size_t at = path.find("(\\d+)"); at != std::string::npos;
>            at = path.find("(\\d+)")) {
>         path.replace(at, 5, "ID");
>       }
>       listed.push_back(std::string(method) + " " + path);
>     };
>     const auto get = [&](const std::string& path, httplib::Server::Handler handler) {
>       note("GET", path);
>       server.Get(path, std::move(handler));
>     };
>     const auto post = [&](const std::string& path, httplib::Server::Handler handler) {
>       note("POST", path);
>       server.Post(path, std::move(handler));
>     };
>     const auto remove = [&](const std::string& path, httplib::Server::Handler handler) {
>       note("DELETE", path);
>       server.Delete(path, std::move(handler));
>     };
>     get(v1 + "info", json([this](const Request&) {
>           const api::ApiVersion v = engine->version();
>           return "{\"protocol\":1,\"engine\":\"" + std::to_string(v.major) + "." +
>                  std::to_string(v.minor) + "." + std::to_string(v.patch) +
>                  "\",\"surface_paths\":[\"mesh\",\"direct\",\"witnesses\"]}";
>         }));
>     get(v1 + "state", json([this](const Request&) { return state(); }));
>     post(v1 + "models", json([this](const Request& q) { return open(q); }));
>     remove(model, json([this](const Request& q) {
>              close(find(models, q));
>              return std::string("{}");
>            }));
>     get(model + "/view", json([this](const Request& q) { return view(*find(models, q)); }));
>     get(model + "/patches",
>         json([this](const Request& q) { return patches(*find(models, q), q); }));
>     get(model + "/face", json([this](const Request& q) { return face(*find(models, q), q); }));
>     get(model + "/record", json([this](const Request& q) { return record(*find(models, q), q); }));
>     get(model + "/document", json([this](const Request& q) { return document(*find(models, q)); }));
>     post(model + "/set", json([this](const Request& q) { return set(*find(models, q), q); }));
>     post(model + "/edit", json([this](const Request& q) { return edit(*find(models, q), q); }));
>     post(model + "/undo", json([this](const Request& q) { return undo(*find(models, q), true); }));
>     post(model + "/redo", json([this](const Request& q) { return undo(*find(models, q), false); }));
>     post(model + "/fingerprint",
>          json([this](const Request& q) { return fingerprint(*find(models, q)); }));
>     post(model + "/probe", json([this](const Request& q) { return probe(*find(models, q), q); }));
>     post(model + "/pick", json([this](const Request& q) { return pick(*find(models, q), q); }));
>     post(model + "/curvature",
>          json([this](const Request& q) { return curvature(*find(models, q), q); }));
>     post(model + "/surface",
>          json([this](const Request& q) { return surface(find(models, q), q); }));
>     post(model + "/direct", json([this](const Request& q) { return direct(find(models, q), q); }));
>     post(model + "/witnesses",
>          json([this](const Request& q) { return witnesses(find(models, q), q); }));
>     post(model + "/slice", json([this](const Request& q) { return slice(find(models, q), q); }));
>     post(model + "/deviation",
>          json([this](const Request& q) { return deviation(find(models, q), q); }));
>     post(model + "/dfm", json([this](const Request& q) { return dfm(find(models, q), q); }));
>     get(job + "/result", [this](const Request& q, Response& r) {
>       r.set_content(result(*find(works, q)), "application/octet-stream");
>     });
>     get(job + "/picture", [this](const Request& q, Response& r) {
>       r.set_content(picture(*find(works, q)), "application/octet-stream");
>     });
>     remove(job, json([this](const Request& q) { return drop(find(works, q)); }));
>     if (!config.web.empty()) server.set_mount_point("/", config.web);
>   }
>
>   void stop() {
>     server.stop();
>     if (thread.joinable()) thread.join();
>     for (const auto& [id, work] : works) work->job().cancel();
>     for (const auto& [id, m] : models) m->load->cancel();
>     works.clear();
>     models.clear();
>   }
>
>   // Where it listens: 127.0.0.1, this computer only, unless it was given an address (--listen).
>   std::string address() const { return config.listen.empty() ? "127.0.0.1" : config.listen; }
>
>   Config config;
>   std::string key;
>   int port = 0;
>   std::unique_ptr<api::Engine> engine;  // outlives its jobs
>   std::mutex mutex;                     // for the two lists
>   std::uint64_t next = 1;
>   std::map<std::uint64_t, std::shared_ptr<Model>> models;
>   std::map<std::uint64_t, std::shared_ptr<Work>> works;
>   std::vector<std::string> listed;  // the requests, as "METHOD path"
>   httplib::Server server;
>   std::thread thread;
> };
>
> Service::Service(const Config& config) : impl_(std::make_unique<Impl>(config)) {}
> Service::~Service() { stop(); }
>
> bool Service::start() {
>   Impl& s = *impl_;
>   if (!listen_problem(s.config.listen).empty()) return false;  // never every address at once
>   if (s.config.port == 0) {
>     s.port = s.server.bind_to_any_port(s.address());
>   } else if (s.server.bind_to_port(s.address(), s.config.port)) {
>     s.port = s.config.port;
>   }
>   if (s.port <= 0) return false;
>   s.thread = std::thread([&s] { s.server.listen_after_bind(); });
>   s.server.wait_until_ready();
>   return true;
> }
> void Service::wait() {
>   if (impl_->thread.joinable()) impl_->thread.join();
> }
> void Service::stop() { impl_->stop(); }
> int Service::port() const { return impl_->port; }
> const std::vector<std::string>& Service::requests() const { return impl_->listed; }
> const std::string& Service::key() const { return impl_->key; }
> std::string Service::url() const {
>   return "http://" + impl_->address() + ":" + std::to_string(impl_->port) + "/?key=" + impl_->key;
> }
> std::string Service::banner() const {
>   std::string out = "The viewer runs at\n  " + url() + "\n";
>   if (!impl_->config.listen.empty()) {
>     out +=
>         "Send this link to the others on the network. Everyone with the link sees every open "
>         "file.\n";
>   }
>   return out + "Close this window to end it.\n";
> }
>
> std::string listen_problem(const std::string& address) {
>   if (address == "0.0.0.0" || address == "::" || address == "[::]") {
>     return address +
>            " would answer on every network of this computer: give the address the others "
>            "type, such as 192.168.1.20";
>   }
>   if (address.find(':') != std::string::npos) {
>     return "give an IPv4 address or the name of this computer, such as 192.168.1.20";
>   }
>   return "";
> }
>
> }  // namespace fg::service
> ```
<!-- context:end -->

## Connections
- [[dot-banner()]] - `contains` [EXTRACTED]
- [[dot-key()_1]] - `contains` [EXTRACTED]
- [[dot-port()]] - `contains` [EXTRACTED]
- [[dot-requests()]] - `contains` [EXTRACTED]
- [[dot-start()]] - `contains` [EXTRACTED]
- [[dot-stop()]] - `contains` [EXTRACTED]
- [[dot-url()]] - `contains` [EXTRACTED]
- [[dot-wait()_1]] - `contains` [EXTRACTED]
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Model_2]] - `contains` [EXTRACTED]
- [[Refused_2]] - `contains` [EXTRACTED]
- [[ServiceService()]] - `contains` [EXTRACTED]
- [[Work]] - `contains` [EXTRACTED]
- [[add_samples()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[body_of()]] - `contains` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cookie()]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[dfm_pack()]] - `contains` [EXTRACTED]
- [[direct_pack()]] - `contains` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face.h]] - `imports` [EXTRACTED]
- [[features_command.h]] - `imports` [EXTRACTED]
- [[fgfingerprint.h]] - `imports` [EXTRACTED]
- [[gpu_json()]] - `contains` [EXTRACTED]
- [[http.h]] - `imports` [EXTRACTED]
- [[id_json()]] - `contains` [EXTRACTED]
- [[impl_]] - `contains` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[listen_problem()]] - `contains` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[map_pack()]] - `contains` [EXTRACTED]
- [[mutex_17]] - `imports` [EXTRACTED]
- [[new_key()]] - `contains` [EXTRACTED]
- [[number()_2]] - `contains` [EXTRACTED]
- [[optional_6]] - `imports` [EXTRACTED]
- [[pack.h]] - `imports` [EXTRACTED]
- [[probe.h]] - `imports` [EXTRACTED]
- [[put()_1]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[same()_3]] - `contains` [EXTRACTED]
- [[service.h]] - `imports` [EXTRACTED]
- [[singles()]] - `contains` [EXTRACTED]
- [[slice_pack()]] - `contains` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[surface_pack()]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vec()]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]
- [[view_json()]] - `contains` [EXTRACTED]
- [[witness_pack()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344