---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# probe.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/probe.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp) · 391 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- 2026-12-07 · `ff5a1bbd8` · Engine: designed parts give exact distances and run on the GPU
- 2026-12-07 · `5f9bd6a38` · GPU answers state the full allowance for a file's gaps
- 2026-12-07 · `a17c305d6` · fg view and fg probe use the GPU
- 2026-12-05 · `6e7df464a` · fg: the features command, --set, and the feature in probe's answer
- 2026-12-05 · `bfdd35604` · api, fg: a shape file loads, is probed and is cut like a STEP file
- and 1 earlier

> [!abstract]- Full source (391 lines)
> ```cpp
> #include "probe.h"
>
> #include <algorithm>
> #include <charconv>
> #include <cmath>
> #include <cstdio>
> #include <fstream>
> #include <optional>
> #include <string_view>
> #include <thread>
>
> #include "fieldgeom/api/checks.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/query/query.h"
> #include "model.h"
>
> namespace fg::cli {
> namespace {
>
> const char* const kProbeUsage =
>     "usage:\n"
>     "  fg probe <file> <x> <y> <z> [--set <name>=<value>]... [--gpu] [--json]\n"
>     "                  [--overlap-check all|freeform]\n"
>     "  fg probe <file> --points <file> [--set <name>=<value>]... [--gpu] [--json]\n"
>     "                  [--overlap-check all|freeform]\n"
>     "  fg probe <file> <x> <y> <z> --curvature   also the two curvatures of the surface nearest\n"
>     "                  to the point, from the one face that wins there\n"
>     "coordinates are in millimetres; a points file holds three numbers per line\n"
>     "--gpu: answers from the GPU where it is within 0.001 mm, on top of the gaps of the file\n";
>
> // What --gpu asks for (docs/reports/STEP5.md, stage 3).
> constexpr double kGpuWithin = 0.001;
>
> // A finite number that is the whole of `text`.
> bool number(std::string_view text, double& out) {
>   if (!text.empty() && text.front() == '+') text.remove_prefix(1);
>   if (text.empty()) return false;
>   const auto r = std::from_chars(text.data(), text.data() + text.size(), out);
>   return r.ec == std::errc() && r.ptr == text.data() + text.size() && std::isfinite(out);
> }
>
> // The shortest text that reads back as the same number.
> std::string text_of(double v) {
>   if (std::isnan(v)) return "not a number";
>   if (std::isinf(v)) return v > 0 ? "infinite" : "-infinite";
>   if (v == 0.0) return "0";  // also for the zero that carries a minus sign
>   char buffer[40];
>   const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
>   return std::string(buffer, end);
> }
> std::string text_of(const Vec3& v) {
>   return "(" + text_of(v.x) + ", " + text_of(v.y) + ", " + text_of(v.z) + ")";
> }
>
> // One point per line. False, with `why`, at the first line that is not one.
> bool read_points(const std::string& path, std::vector<Vec3>& out, std::string& why) {
>   std::ifstream in(path, std::ios::binary);
>   if (!in) {
>     why = "cannot open \"" + path + "\"";
>     return false;
>   }
>   std::string line;
>   for (std::size_t n = 1; std::getline(in, line); ++n) {
>     double v[3] = {};
>     int found = 0;
>     bool bad = false;
>     std::size_t at = 0;
>     const auto is_gap = [](char c) {
>       return c == ' ' || c == '\t' || c == ',' || c == ';' || c == '\r';
>     };
>     while (at < line.size() && !bad) {
>       if (is_gap(line[at])) {
>         ++at;
>         continue;
>       }
>       if (found == 0 && line[at] == '#') break;
>       std::size_t end = at;
>       while (end < line.size() && !is_gap(line[end])) ++end;
>       bad = found == 3 || !number(std::string_view(line).substr(at, end - at), v[found]);
>       ++found;
>       at = end;
>     }
>     if (found == 0 && !bad) continue;
>     if (bad || found != 3) {
>       why = "\"" + path + "\", line " + std::to_string(n) +
>             ": expected three numbers, a point in millimetres";
>       return false;
>     }
>     out.push_back({v[0], v[1], v[2]});
>   }
>   return true;
> }
>
> const char* side_of(const eval::Sample& s) {
>   if (s.value > s.error_bound) return "outside";
>   if (s.value < -s.error_bound) return "inside";
>   return std::isfinite(s.error_bound) ? "on the surface, within the bound" : "not known";
> }
>
> // What a sample's patch is, in the words of the file.
> struct Named {
>   api::PatchInfo info;
>   const io::Part* part = nullptr;
>   const brep::Face* face = nullptr;
>   const char* surface = "";
>   std::string occurrence;
>   const graph::Node* node = nullptr;  // the primitive, where the surface is not an imported one
>   const graph::Feature* feature = nullptr;  // the feature the surface belongs to, if any
>   graph::Owner owner;                       // and under which face name
> };
> Named name(const api::Scene& scene, const eval::Sample& s) {
>   Named out;
>   out.owner =
>       graph::owner_of(scene.features, scene.graph, {graph::NodeId{s.patch.node()}, s.patch.face()});
>   out.feature = scene.features.find(out.owner.feature);
>   out.info = api::describe(scene, s.patch);
>   if (!out.info.known) {
>     out.node = scene.graph.find(graph::NodeId{s.patch.node()});
>     return out;
>   }
>   out.part = &scene.import.parts[out.info.part];
>   out.occurrence = api::path_text(scene, out.info);
>   if (out.info.has_face) {
>     out.face = &out.part->model.faces[out.info.face];
>     if (out.face->surface < out.part->model.surfaces.size()) {
>       out.surface = brep::to_string(out.part->model.surfaces[out.face->surface].kind);
>     }
>   }
>   return out;
> }
>
> void write_text(const api::Scene& scene, const Vec3& p, const eval::Sample& s,
>                 const std::optional<query::Closest>& closest, std::string& out) {
>   const Named n = name(scene, s);
>   out += "point " + text_of(p) + " mm\n";
>   out += "  value        " + text_of(s.value) + " mm, " + side_of(s) + "\n";
>   out += "  error bound  " + text_of(s.error_bound) + " mm\n";
>   out += std::string("  status       ") + eval::to_string(s.status) + "\n";
>   out += "  gradient     " + text_of(s.gradient) + "\n";
>   if (!s.patch.none()) {
>     const char* role = role_name(s.patch.role());
>     out += "  face id      " + to_text(s.patch) + " (" + (role != nullptr ? role : "?") + ")\n";
>   }
>   if (n.part != nullptr) {
>     out += "  part         \"" + n.part->name + "\"";
>     if (n.part->model.solids.size() > 1) out += ", solid " + std::to_string(n.info.solid + 1);
>     out += "\n";
>   }
>   if (n.face != nullptr) {
>     out += "  face         #" + std::to_string(n.face->source.entity_id) + " " +
>            std::string(n.face->source.entity_type) + ", " + n.surface;
>     if (!n.face->name.empty()) out += ", \"" + n.face->name + "\"";
>     out += "\n";
>   }
>   if (!n.occurrence.empty()) out += "  occurrence   " + n.occurrence + "\n";
>   if (n.node != nullptr) {
>     out += "  node         #" + std::to_string(n.node->id.v) + " " +
>            std::string(graph::kind_name(n.node->kind));
>     if (!n.node->name.empty()) out += " \"" + n.node->name + "\"";
>     out += ", face " + std::to_string(s.patch.face()) + "\n";
>   }
>   if (n.feature != nullptr) {
>     out += "  feature      #" + std::to_string(n.feature->id.v) +
>            (n.feature->name.empty() ? "" : " \"" + n.feature->name + "\"") + ", " + n.feature->kind;
>     if (!n.owner.role.empty()) {
>       out += ", face \"" + n.owner.role + "\"" +
>              (n.owner.number > 1 ? " " + std::to_string(n.owner.number) : "");
>     }
>     out += "\n";
>   }
>   if (closest && closest->found) out += "  closest      " + text_of(closest->point) + "\n";
> }
>
> void vector(JsonWriter& w, const Vec3& v) {
>   w.begin_array(true).exact(v.x).exact(v.y).exact(v.z).end_array();
> }
>
> }  // namespace
>
> void sample_json(const api::Scene& scene, const Vec3& p, const eval::Sample& s,
>                  const std::optional<query::Closest>& closest, JsonWriter& w) {
>   const Named n = name(scene, s);
>   w.begin_object();
>   w.key("point");
>   vector(w, p);
>   w.key("value").exact(s.value);
>   w.key("error_bound").exact(s.error_bound);
>   w.key("status").text(eval::to_string(s.status));
>   w.key("side").text(side_of(s));
>   w.key("gradient");
>   vector(w, s.gradient);
>   w.key("provenance");
>   api::patch_json(s.patch, w);
>   if (n.part != nullptr) {
>     w.key("part").text(n.part->name);
>     w.key("part_index").count(n.info.part);
>     w.key("solid").count(n.info.solid);
>     w.key("occurrence").text(n.occurrence);
>   }
>   if (n.face != nullptr) {
>     w.key("face").begin_object(true);
>     w.key("index").count(n.info.face);
>     w.key("entity").count(n.face->source.entity_id);
>     w.key("type").text(n.face->source.entity_type);
>     w.key("surface").text(n.surface);
>     w.key("name").text(n.face->name);
>     w.end_object();
>   }
>   if (n.node != nullptr) {
>     w.key("node").begin_object(true);
>     w.key("id").count(n.node->id.v);
>     w.key("kind").text(graph::kind_name(n.node->kind));
>     w.key("name").text(n.node->name);
>     w.key("face").count(s.patch.face());
>     w.end_object();
>   }
>   if (n.feature != nullptr) {
>     w.key("feature").begin_object(true);
>     w.key("id").count(n.feature->id.v);
>     w.key("name").text(n.feature->name);
>     w.key("kind").text(n.feature->kind);
>     w.key("role").text(n.owner.role);  // empty: under the feature's maker, without a name
>     w.key("number").count(n.owner.number);
>     w.end_object();
>   }
>   if (closest && closest->found) {
>     w.key("closest");
>     vector(w, closest->point);
>   }
>   w.end_object();
> }
>
> namespace {
>
> // The two curvatures in words: a radius where the surface bends, "straight" where it does not.
> void write_curvature(const query::Curvature& c, std::string& out) {
>   if (!c.found) {
>     out += "curvature  none: " + c.why + "\n";
>     return;
>   }
>   const auto bend_text = [](double k) {
>     if (k == 0.0) return std::string("straight");
>     char buffer[64];
>     std::snprintf(buffer, sizeof buffer, "%.17g 1/mm, radius %.17g mm", k,
>                   query::Curvature::radius(k));
>     return std::string(buffer);
>   };
>   out += "curvature  k1 " + bend_text(c.k1) + "\n";
>   out += "           k2 " + bend_text(c.k2) + "\n";
>   out += std::string("           by ") + query::to_string(c.by) + ", " +
>          std::to_string(c.evaluations) + " evaluation(s) of one face, record " + to_text(c.patch) +
>          "\n";
> }
>
> }  // namespace
>
> int probe(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   const auto usage = [&](const std::string& why) {
>     err += "fg probe: " + why + "\n" + kProbeUsage + kSetUsage + kOverlapUsage;
>     return 1;
>   };
>   std::string file;
>   std::string points_file;
>   bool from_file = false;
>   bool json = false;
>   bool gpu = false;
>   bool bend = false;
>   brep::OverlapCheck overlap = brep::OverlapCheck::All;
>   std::vector<std::string> numbers;
>   std::vector<std::string> sets;
>   for (std::size_t i = 1; i < args.size(); ++i) {
>     if (args[i] == "--json") {
>       json = true;
>     } else if (args[i] == "--gpu") {
>       gpu = true;
>     } else if (args[i] == "--curvature") {
>       bend = true;
>     } else if (args[i] == "--overlap-check") {
>       if (i + 1 == args.size() || !overlap_check(args[i + 1], overlap)) {
>         return usage("--overlap-check takes all or freeform");
>       }
>       ++i;
>     } else if (args[i] == "--set") {
>       if (i + 1 == args.size()) return usage("--set takes name=value");
>       sets.push_back(args[++i]);
>     } else if (args[i] == "--points") {
>       if (from_file || i + 1 == args.size()) return usage("--points needs one file");
>       from_file = true;
>       points_file = args[++i];
>     } else if (file.empty()) {
>       file = args[i];
>     } else {
>       numbers.push_back(args[i]);
>     }
>   }
>   if (file.empty()) return usage("no file given");
>   if (bend && from_file) return usage("--curvature is for one point, not a points file");
>   std::vector<Vec3> points;
>   if (from_file) {
>     if (!numbers.empty()) return usage("give a point or a points file, not both");
>     std::string why;
>     if (!read_points(points_file, points, why)) {
>       err += "fg probe: " + why + "\n";
>       return 1;
>     }
>   } else {
>     double v[3] = {};
>     if (numbers.size() != 3) return usage("a point is three numbers: x y z");
>     for (std::size_t k = 0; k < 3; ++k) {
>       if (!number(numbers[k], v[k])) return usage("\"" + numbers[k] + "\" is not a number");
>     }
>     points.push_back({v[0], v[1], v[2]});
>   }
>
>   // Many points are split over the processors. No result depends on it.
>   api::EngineConfig config;
>   config.threads = from_file ? std::max(1U, std::thread::hardware_concurrency()) : 1U;
>   config.gpu = gpu;
>   config.overlap_check = overlap;
>   const auto engine = api::Engine::create(config);
>   const std::shared_ptr<const api::Scene> scene =
>       load_model(*engine, file, sets, "fg probe", err).scene;
>   if (scene == nullptr) return 1;
>   // What the field cannot answer, said once, before the answers.
>   for (const Diagnostic& d : scene->diagnostics.items()) {
>     if (d.severity != Severity::Info) {
>       err += std::string("fg probe: ") + to_string(d.severity) + " " + d.code + ": " + d.message +
>              (d.effect.empty() ? "" : " (" + d.effect + ")") + "\n";
>     }
>   }
>   const bool errors = scene->import.diagnostics.has_errors() || scene->diagnostics.has_errors();
>   if (scene->program == nullptr) {
>     err += "fg probe: \"" + file + "\" has no field: there is nothing to evaluate\n";
>     return 2;
>   }
>
>   eval::EvalOptions options;
>   options.within_mm = gpu ? kGpuWithin : 0.0;
>   const auto job = engine->evaluate(scene, points, options);
>   const api::JobState evaluated = job->wait();
>   if (evaluated != api::JobState::Succeeded) {
>     err += "fg probe: " +
>            (evaluated == api::JobState::Failed ? job->failure() : std::string("cancelled")) + "\n";
>     return 1;
>   }
>   const std::span<const eval::Sample> samples = job->samples();
>   if (const api::GpuUse& use = job->gpu(); gpu) {
>     err += "fg probe: the GPU answered " + std::to_string(use.points - use.left) + " of " +
>            std::to_string(points.size()) + " point(s)" + (use.why.empty() ? "" : ": " + use.why) +
>            "\n";
>   }
>   // The nearest surface point is given for a single point only: it costs a second evaluation.
>   std::optional<query::Closest> closest;
>   if (!from_file) closest = query::closest_point(*scene->field(), points[0]);
>   Diagnostics none;
>   scene->no_faces(none);
>   for (const Diagnostic& d : none.items()) {
>     err += "fg probe: info " + d.code + ": " + d.message + " (" + d.effect + ")" + "\n";
>   }
>
>   if (json) {
>     JsonWriter w;
>     w.begin_object();
>     w.key("file").text(scene->import.file.name);
>     w.key("units").text("mm");
>     w.key("sign").text("negative inside");
>     w.key("points").begin_array();
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       sample_json(*scene, points[i], samples[i], closest, w);
>     }
>     w.end_array();
>     if (bend) {
>       w.key("curvature");
>       api::write_json(api::curvature(*scene, points[0]), w);
>     }
>     w.end_object();
>     out += w.take();
>   } else {
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       write_text(*scene, points[i], samples[i], closest, out);
>     }
>     if (bend) write_curvature(api::curvature(*scene, points[0]), out);
>   }
>   return errors ? 2 : 0;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[Named]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[model_37]] - `imports` [EXTRACTED]
- [[name()]] - `contains` [EXTRACTED]
- [[number()_3]] - `contains` [EXTRACTED]
- [[optional_6]] - `imports` [EXTRACTED]
- [[probe()_1]] - `contains` [EXTRACTED]
- [[probe.h]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[read_points()]] - `contains` [EXTRACTED]
- [[sample_json()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[side_of()]] - `contains` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[text_of()_1]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[vector()]] - `contains` [EXTRACTED]
- [[write_curvature()]] - `contains` [EXTRACTED]
- [[write_text()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185