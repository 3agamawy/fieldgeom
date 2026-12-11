---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# service.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/service.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp) · 861 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `d1fc275f6` · Service: share on the local network with --listen (item 11)
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `c1bba184b` · Count the points the card leaves to the processor by reason
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `7a4fac69d` · Take the bricks to the GPU a part of space at a time
- and 1 earlier

> [!abstract]- Full source (861 lines)
> ```cpp
> #include "service.h"
>
> #include <algorithm>
> #include <charconv>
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
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
> #include "fieldgeom/graph/fingerprint.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/io/stl.h"
> #include "fieldgeom/query/query.h"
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
>
>   std::shared_ptr<const api::Scene> scene() {
>     if (load->progress().state != api::JobState::Succeeded) throw Refused(409, "not loaded");
>     const std::lock_guard<std::mutex> lock(mutex);
>     load->wait();
>     return load->scene();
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
>   std::unique_ptr<api::EvalJob> eval;  // a cut or a map
>   io::TriangleMesh mesh;               // of a map
>   std::string name;                    // of its file
>   std::mutex mutex;
>
>   api::Job& job() const {
>     return surface != nullptr ? static_cast<api::Job&>(*surface) : static_cast<api::Job&>(*eval);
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
>   Pack pack;
>   pack.add<float>("points", "f32", singles(work.mesh.points));
>   pack.add<std::uint32_t>("triangles", "u32", work.mesh.triangles);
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
>     put(w, work.mesh.points[worst]);
>   }
>   gpu_json(w, work.eval->gpu());
>   w.end_object();
>   return pack.take(w.take());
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
>     if (m->load->wait() == api::JobState::Succeeded) engine->forget(m->load->scene());
>   }
>
>   // ------------------------------------------------------------------ questions
>   static std::string view(Model& m) {
>     const std::shared_ptr<const api::Scene> scene = m.scene();
>     const std::lock_guard<std::mutex> lock(m.mutex);
>     if (m.view.empty()) m.view = view_json(*scene);
>     return m.view;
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
>   std::string surface(const std::shared_ptr<Model>& m, const Request& q) {
>     const std::shared_ptr<const api::Scene> scene = m->solid();
>     const JsonValue in = body_of(q);
>     mesh::SurfaceOptions options;
>     if (in.get("tolerance") != nullptr)
>       options.tolerance = number(in.get("tolerance"), "tolerance");
>     auto work = std::make_shared<Work>();
>     work->kind = "surface";
>     work->model = m;
>     work->surface = engine->surface(scene, options);
>     return add(std::move(work));
>   }
>
>   std::shared_ptr<Work> look(const std::shared_ptr<Model>& m, const char* kind,
>                              std::vector<Vec3> points) {
>     auto work = std::make_shared<Work>();
>     work->kind = kind;
>     work->model = m;
>     eval::EvalOptions options;
>     options.within_mm = kLookWithin;
>     work->eval = engine->evaluate(m->solid(), std::move(points), options);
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
>     std::shared_ptr<Work> work = look(m, "deviation", mesh.points);
>     work->mesh = std::move(mesh);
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
>     if (!work.mesh.points.empty()) return map_pack(work, work.eval->samples());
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
>     server.Get(v1 + "info", json([this](const Request&) {
>                  const api::ApiVersion v = engine->version();
>                  return "{\"protocol\":1,\"engine\":\"" + std::to_string(v.major) + "." +
>                         std::to_string(v.minor) + "." + std::to_string(v.patch) + "\"}";
>                }));
>     server.Get(v1 + "state", json([this](const Request&) { return state(); }));
>     server.Post(v1 + "models", json([this](const Request& q) { return open(q); }));
>     server.Delete(model, json([this](const Request& q) {
>                     close(find(models, q));
>                     return std::string("{}");
>                   }));
>     server.Get(model + "/view", json([this](const Request& q) { return view(*find(models, q)); }));
>     server.Get(model + "/patches",
>                json([this](const Request& q) { return patches(*find(models, q), q); }));
>     server.Get(model + "/face",
>                json([this](const Request& q) { return face(*find(models, q), q); }));
>     server.Post(model + "/probe",
>                 json([this](const Request& q) { return probe(*find(models, q), q); }));
>     server.Post(model + "/pick",
>                 json([this](const Request& q) { return pick(*find(models, q), q); }));
>     server.Post(model + "/surface",
>                 json([this](const Request& q) { return surface(find(models, q), q); }));
>     server.Post(model + "/slice",
>                 json([this](const Request& q) { return slice(find(models, q), q); }));
>     server.Post(model + "/deviation",
>                 json([this](const Request& q) { return deviation(find(models, q), q); }));
>     server.Get(job + "/result", [this](const Request& q, Response& r) {
>       r.set_content(result(*find(works, q)), "application/octet-stream");
>     });
>     server.Get(job + "/picture", [this](const Request& q, Response& r) {
>       r.set_content(picture(*find(works, q)), "application/octet-stream");
>     });
>     server.Delete(job, json([this](const Request& q) { return drop(find(works, q)); }));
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
- [[cmath]] - `imports` [EXTRACTED]
- [[cookie()]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face.h]] - `imports` [EXTRACTED]
- [[gpu_json()]] - `contains` [EXTRACTED]
- [[http.h]] - `imports` [EXTRACTED]
- [[id_json()]] - `contains` [EXTRACTED]
- [[impl_]] - `contains` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[listen_problem()]] - `contains` [EXTRACTED]
- [[map_16]] - `imports` [EXTRACTED]
- [[map_pack()]] - `contains` [EXTRACTED]
- [[mutex_16]] - `imports` [EXTRACTED]
- [[new_key()]] - `contains` [EXTRACTED]
- [[number()_2]] - `contains` [EXTRACTED]
- [[optional_4]] - `imports` [EXTRACTED]
- [[pack.h]] - `imports` [EXTRACTED]
- [[probe.h]] - `imports` [EXTRACTED]
- [[put()]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[same()_2]] - `contains` [EXTRACTED]
- [[service.h]] - `imports` [EXTRACTED]
- [[singles()]] - `contains` [EXTRACTED]
- [[slice_pack()]] - `contains` [EXTRACTED]
- [[span_37]] - `imports` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[surface_pack()]] - `contains` [EXTRACTED]
- [[thread_4]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vec()]] - `contains` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]
- [[view_json()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294