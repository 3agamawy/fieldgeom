---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# cli.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/cli.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp) · 386 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-08 · `68ff55b4a` · fg simulate: does a tool come too close to a part or its fixture?
- 2026-12-07 · `a17c305d6` · fg view and fg probe use the GPU
- 2026-12-07 · `a98fbe217` · fg fingerprint and fg view: the formula of a shape file
- 2026-12-07 · `8a876e348` · fg fingerprint
- 2026-12-06 · `098ece88e` · fg view: shaded surface for shape files, legends with scales, layout
- 2026-12-05 · `6e7df464a` · fg: the features command, --set, and the feature in probe's answer
- 2026-12-05 · `bfdd35604` · api, fg: a shape file loads, is probed and is cut like a STEP file
- and 4 earlier

> [!abstract]- Full source (386 lines)
> ```cpp
> #include "cli.h"
>
> #include <algorithm>
> #include <charconv>
> #include <filesystem>
> #include <fstream>
> #include <map>
> #include <set>
> #include <system_error>
> #include <thread>
>
> #include "checks_command.h"
> #include "features_command.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/version.h"
> #include "fingerprint.h"
> #include "model.h"
> #include "probe.h"
> #include "simulate.h"
> #include "view.h"
>
> namespace fg::cli {
> namespace {
>
> const char* const kUsage =
>     "usage:\n"
>     "  fg inspect <file> [--json]        report what is in a model file\n"
>     "  fg view <file>... [--out <dir>]   write one web page per model (default: out/view)\n"
>     "                    [--slices <n>]  cuts through the field per axis, 0 to 25 (default: 5)\n"
>     "                    [--surface]     a shaded surface for STEP files too (slow: each takes\n"
>     "                                    from seconds to minutes). Shape files always have one\n"
>     "                    [--no-gpu]      draw the surface on the processor, not the GPU\n"
>     "                    [--overlap-check all|freeform]\n"
>     "                                    which solids are searched for a surface that passes\n"
>     "                                    through itself (default: all)\n"
>     "  fg probe <file> <x> <y> <z>       the signed distance to a model at a point, in mm\n"
>     "  fg probe <file> --points <file>   the same at every point of a text file\n"
>     "                  [--json]\n"
>     "                  [--gpu]           on the GPU, within 0.001 mm: for many points\n"
>     "                  [--curvature]     one point: also the two curvatures of the surface there\n"
>     "                  [--overlap-check all|freeform]\n"
>     "  fg features <file> [--json]       the features of a model, the state each is in, and\n"
>     "                                    which surfaces belong to none. For an imported part:\n"
>     "                                    the round features recognised on it\n"
>     "  fg dfm <file> walls|corners|reach|clearance ...\n"
>     "                                    thin walls, inside corners against a tool radius, what\n"
>     "                                    a tool reaches from one side, the distance to a fixture\n"
>     "  fg mesh <file> --out <file.stl>   the surface as triangles with corners on the edges of\n"
>     "                                    the part, each triangle with the record of its face\n"
>     "  fg fingerprint <file>...          a code for a part that stays the same when it is moved\n"
>     "                                    or turned, and changes when the part does\n"
>     "                 [--equation]       also the equation of its field\n"
>     "                 [--check]          and whether both hold\n"
>     "  fg simulate <setup.json> [--json] does a tool come too close to a part or its fixture?\n"
>     "  fg version\n"
>     "All but simulate take a STEP file or a shape file (the engine's own JSON), but inspect takes "
>     "only STEP.\n"
>     "probe, features, fingerprint, dfm and mesh also take --set <name>=<value>: a parameter of a "
>     "shape file\n"
>     "gets a new value before the field is built (the file is not written).\n";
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
>     } else if (c == '"') {
>       out += "&quot;";
>     } else {
>       out += c;
>     }
>   }
>   return out;
> }
>
> int inspect(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   std::string path;
>   bool json = false;
>   for (std::size_t i = 1; i < args.size(); ++i) {
>     if (args[i] == "--json") {
>       json = true;
>     } else if (path.empty() && !args[i].starts_with("--")) {
>       path = args[i];
>     } else {
>       err += "fg inspect: unexpected \"" + args[i] + "\"\n" + kUsage;
>       return 1;
>     }
>   }
>   if (path.empty()) {
>     err += std::string("fg inspect: no file given\n") + kUsage;
>     return 1;
>   }
>   const auto engine = api::Engine::create();
>   const auto job = engine->import_file(path);
>   const api::JobState state = job->wait();
>   if (state != api::JobState::Succeeded) {
>     err += "fg inspect: " +
>            (state == api::JobState::Failed ? job->failure() : std::string("cancelled")) + "\n";
>     return 1;
>   }
>   const io::ImportResult& r = job->result();
>   const io::ModelExtent extent = io::measure(r);
>   out += json ? io::report_json(r, extent) : io::report_text(r, extent);
>   return r.diagnostics.has_errors() ? 2 : 0;
> }
>
> // One line of the index of a `fg view` run.
> struct Viewed {
>   std::string file;    // as given
>   std::string page;    // the page's file name, empty when none was written
>   std::string status;  // "loaded", "partly", "no solid", "failed" (could not be read or written)
>   std::string note;    // what was left out, or why it failed
>   std::uint64_t parts = 0, solids = 0, faces = 0, edges = 0, not_drawn = 0;
>   std::uint64_t spline_edges = 0, faces_not_exact = 0, errors = 0, warnings = 0;
> };
>
> std::string index_page(const std::vector<Viewed>& rows) {
>   std::string h =
>       "<!doctype html>\n<html lang=\"en\"><head><meta charset=\"utf-8\">"
>       "<title>fieldgeom views</title>\n<style>"
>       "body{background:#14171c;color:#dfe3ea;font:13px/1.5 \"Segoe UI\",system-ui,sans-serif;"
>       "margin:24px}table{border-collapse:collapse}td,th{padding:4px 14px 4px 0;text-align:left;"
>       "border-bottom:1px solid #2c323c;vertical-align:top}th{color:#8e97a6;font-weight:500}"
>       "td.n{text-align:right}a{color:#6cb6ff}.loaded{color:#63d297}.partly{color:#f2c14e}"
>       ".failed,.nosolid{color:#ff6b6b}.dim{color:#8e97a6}</style></head><body>\n"
>       "<h1 style=\"font-size:18px\">Models read by fieldgeom</h1>\n"
>       "<p class=\"dim\">One page per model: its edges in 3D and the inspection report. "
>       "\"partly\" says what was left out.</p>\n<table>\n"
>       "<tr><th>Model</th><th>Status</th><th>Parts</th><th>Solids</th><th>Faces</th>"
>       "<th>not exact yet</th><th>Edges</th><th>on B-splines</th><th>not drawn</th>"
>       "<th>Errors</th><th>Warnings</th><th>Left out, or why it failed</th></tr>\n";
>   for (const Viewed& v : rows) {
>     const std::string name = html_text(std::filesystem::path(v.file).filename().string());
>     std::string css = v.status;  // the class that colours it: "no solid" is "nosolid"
>     std::erase(css, ' ');
>     h += "<tr><td>" +
>          (v.page.empty() ? name : "<a href=\"" + html_text(v.page) + "\">" + name + "</a>") +
>          "</td><td class=\"" + css + "\">" + v.status + "</td>";
>     for (const std::uint64_t n : {v.parts, v.solids, v.faces, v.faces_not_exact, v.edges,
>                                   v.spline_edges, v.not_drawn, v.errors, v.warnings}) {
>       h += "<td class=\"n\">" + std::to_string(n) + "</td>";
>     }
>     h += "<td>" + html_text(v.note) + "</td></tr>\n";
>   }
>   h += "</table>\n</body></html>\n";
>   return h;
> }
>
> int view(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   std::vector<std::string> files;
>   std::string dir = "out/view";
>   unsigned per_axis = 5;
>   bool with_surface = false;
>   bool gpu = true;
>   brep::OverlapCheck overlap = brep::OverlapCheck::All;
>   for (std::size_t i = 1; i < args.size(); ++i) {
>     if (args[i] == "--out" && i + 1 < args.size()) {
>       dir = args[++i];
>     } else if (args[i] == "--slices" && i + 1 < args.size()) {
>       const std::string& n = args[++i];
>       const auto read = std::from_chars(n.data(), n.data() + n.size(), per_axis);
>       if (read.ec != std::errc() || read.ptr != n.data() + n.size() || per_axis > 25) {
>         err += "fg view: --slices takes a number from 0 to 25, not \"" + n + "\"\n" + kUsage;
>         return 1;
>       }
>     } else if (args[i] == "--surface") {
>       with_surface = true;
>     } else if (args[i] == "--no-gpu") {
>       gpu = false;
>     } else if (args[i] == "--overlap-check") {
>       if (i + 1 == args.size() || !overlap_check(args[i + 1], overlap)) {
>         err += std::string("fg view: --overlap-check takes all or freeform\n") + kUsage;
>         return 1;
>       }
>       ++i;
>     } else if (!args[i].starts_with("--")) {
>       files.push_back(args[i]);
>     } else {
>       err += "fg view: unexpected \"" + args[i] + "\"\n" + kUsage;
>       return 1;
>     }
>   }
>   if (files.empty()) {
>     err += std::string("fg view: no file given\n") + kUsage;
>     return 1;
>   }
>   std::error_code ec;
>   std::filesystem::create_directories(dir, ec);
>   if (ec) {
>     err += "fg view: cannot create the folder \"" + dir + "\": " + ec.message() + "\n";
>     return 1;
>   }
>
>   // The slices are many points: they are split over the processors. No result depends on it.
>   api::EngineConfig config;
>   config.threads = std::max(1U, std::thread::hardware_concurrency());
>   config.gpu = gpu;
>   config.overlap_check = overlap;
>   const auto engine = api::Engine::create(config);
>   std::vector<Viewed> rows;
>   std::set<std::string> used_names;
>   int code = 0;
>   for (const std::string& file : files) {
>     Viewed v;
>     v.file = file;
>     const auto job = engine->load_file(file);
>     const api::JobState state = job->wait();
>     if (state != api::JobState::Succeeded) {
>       v.status = "failed";
>       v.note = state == api::JobState::Failed ? job->failure() : "cancelled";
>       out += file + ": failed: " + v.note + "\n";
>       rows.push_back(v);
>       code = 1;
>       continue;
>     }
>     const std::shared_ptr<const api::Scene> scene = job->scene();
>     const io::ImportResult& r = scene->import;
>     // A shape file is the graph itself: nothing is imported, so there is no edge to draw and
>     // no solid to count. What it has is its field, and one that cannot be read has nothing.
>     const bool shape = r.file.format == "fieldgeom shape";
>     if (shape && scene->program == nullptr) {
>       v.status = "failed";
>       for (const Diagnostic& d : scene->diagnostics.items()) {
>         if (d.severity != Severity::Error) continue;
>         v.note = d.code + ": " + d.message;
>         break;
>       }
>       if (v.note.empty()) v.note = "the shape has no field";
>       out += file + ": failed: " + v.note + "\n";
>       rows.push_back(v);
>       code = 1;
>       continue;
>     }
>     const io::ModelExtent extent = io::measure(r);
>     Slices slices = plan_slices(*scene, per_axis, 81);
>     std::string why;
>     if (!evaluate_slices(*engine, scene, slices, why)) {
>       slices.list.clear();
>       slices.note = "the slices could not be evaluated: " + why;
>     }
>     // A shape file has no edges to draw: its surface is traced from the field.
>     std::unique_ptr<api::SurfaceJob> drawing;
>     const mesh::Surface* surface = nullptr;
>     std::string no_surface;
>     std::string drawn_by;
>     if (shape || with_surface) {
>       drawing = engine->surface(scene);
>       const api::JobState drawn = drawing->wait();
>       if (drawn == api::JobState::Succeeded) {
>         surface = &drawing->surface();
>         no_surface = surface->note;
>         // Which one drew it, and if the GPU was wanted and not used, why.
>         const api::GpuUse& use = drawing->gpu();
>         drawn_by = use.used ? " on the GPU" : " on the processor";
>         if (!use.why.empty()) drawn_by += " (GPU: " + use.why + ")";
>       } else {
>         no_surface = drawn == api::JobState::Failed ? drawing->failure() : "cancelled";
>       }
>     }
>     ViewStats stats;
>     const std::string page = view_page(r, extent, stats, view_slices_json(*scene, slices, surface));
>
>     // The page is named after the file. Two files of one name get a number.
>     const std::string base = std::filesystem::path(file).filename().string();
>     std::string name = base + ".html";
>     for (int n = 2; !used_names.insert(name).second; ++n) {
>       name = base + "-" + std::to_string(n) + ".html";
>     }
>     const std::filesystem::path target = std::filesystem::path(dir) / name;
>     std::ofstream stream(target, std::ios::binary);
>     stream.write(page.data(), static_cast<std::streamsize>(page.size()));
>     stream.close();
>     if (!stream) {
>       v.status = "failed";
>       v.note = "cannot write \"" + target.generic_string() + "\"";
>       out += file + ": failed: " + v.note + "\n";
>       rows.push_back(v);
>       code = 1;
>       continue;
>     }
>
>     v.page = name;
>     v.parts = r.parts.size();
>     v.edges = stats.edges;
>     v.not_drawn = stats.edges_not_drawn;
>     v.errors = r.diagnostics.total(Severity::Error);
>     v.warnings = r.diagnostics.total(Severity::Warning);
>     for (const io::Part& part : r.parts) {
>       v.solids += part.model.solids.size();
>       v.faces += part.model.faces.size();
>       for (const brep::Face& f : part.model.faces) {
>         v.faces_not_exact += brep::is_exact(part.model, f) ? 0 : 1;
>       }
>       for (const brep::Edge& e : part.model.edges) {
>         const bool spline = e.curve < part.model.curves.size() &&
>                             part.model.curves[e.curve].kind == brep::CurveKind::BSpline;
>         v.spline_edges += spline ? 1 : 0;
>       }
>     }
>     // What the page does not show of the file: content that is not converted, by kind.
>     std::map<std::string, std::uint64_t> not_converted;
>     for (const io::CensusEntry& c : r.census) {
>       if (c.reported == 0) continue;
>       if (c.treatment == io::Treatment::Unsupported) {
>         not_converted[c.kind.empty() ? c.type : c.kind] += c.reported;
>       } else if (c.treatment == io::Treatment::Unknown) {
>         not_converted["types this reader does not know"] += c.reported;
>       }
>     }
>     const auto add = [&](const std::string& what) {
>       v.note += (v.note.empty() ? "" : "; ") + what;
>     };
>     const bool has_shape = v.solids != 0 || shape;
>     if (!has_shape) add("no solid was read");
>     if (has_shape && per_axis != 0 && slices.list.empty()) add("no slices: " + slices.note);
>     if (!no_surface.empty()) add("no shaded surface: " + no_surface);
>     if (surface != nullptr && (surface->suspect != 0 || surface->open != 0)) {
>       add("parts of the shaded surface are not known to be right: see the page");
>     }
>     if (v.not_drawn != 0) add(std::to_string(v.not_drawn) + " edge(s) not drawn");
>     if (v.errors != 0) add(std::to_string(v.errors) + " error(s): see the page");
>     if (!not_converted.empty()) {
>       std::string list;
>       for (const auto& [kind, n] : not_converted) {
>         list += (list.empty() ? "" : ", ") + kind + " (" + std::to_string(n) + ")";
>       }
>       add("not converted: " + list);
>     }
>     if (!stats.instances_complete) add("more placed parts than the page holds");
>     if (!r.file.complete) add("the file is not complete");
>     // A file without a solid was read: that is not a failure of the reader, and is not called one.
>     v.status = !has_shape ? "no solid" : v.note.empty() ? "loaded" : "partly";
>     if (v.errors != 0 && code == 0) code = 2;
>     if (!has_shape) code = 1;
>     out += file + ": " + v.status + " -> " + target.generic_string() + "  (" +
>            std::to_string(v.edges) + " edges, " + std::to_string(v.not_drawn) + " not drawn, " +
>            std::to_string(slices.list.size()) + " slices, " +
>            (surface == nullptr
>                 ? ""
>                 : std::to_string(surface->triangles.size() / 3) + " triangles" + drawn_by + ", ") +
>            std::to_string(v.errors) + " errors, " + std::to_string(v.warnings) + " warnings)" +
>            (v.note.empty() ? "" : "  left out: " + v.note) + "\n";
>     rows.push_back(v);
>   }
>   if (files.size() > 1) {
>     const std::filesystem::path target = std::filesystem::path(dir) / "index.html";
>     const std::string page = index_page(rows);
>     std::ofstream stream(target, std::ios::binary);
>     stream.write(page.data(), static_cast<std::streamsize>(page.size()));
>     out += "index: " + target.generic_string() + "\n";
>   }
>   return code;
> }
>
> }  // namespace
>
> int run(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   if (args.empty() || args[0] == "help" || args[0] == "--help" || args[0] == "-h") {
>     out += kUsage;
>     return args.empty() ? 1 : 0;
>   }
>   if (args[0] == "version" || args[0] == "--version") {
>     const api::ApiVersion api = api::Engine::create()->version();
>     out += std::string("fieldgeom ") + version_string() + ", engine interface " +
>            std::to_string(api.major) + "." + std::to_string(api.minor) + "." +
>            std::to_string(api.patch) + "\n";
>     return 0;
>   }
>   if (args[0] == "inspect") return inspect(args, out, err);
>   if (args[0] == "view") return view(args, out, err);
>   if (args[0] == "probe") return probe(args, out, err);
>   if (args[0] == "simulate") return simulate(args, out, err);
>   if (args[0] == "features") return features(args, out, err);
>   if (args[0] == "fingerprint") return fingerprint(args, out, err);
>   if (args[0] == "dfm") return dfm(args, out, err);
>   if (args[0] == "mesh") return mesh(args, out, err);
>   err += "fg: unknown command \"" + args[0] + "\"\n" + kUsage;
>   return 1;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [EXTRACTED]
- [[Viewed]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[checks_command.h]] - `imports` [EXTRACTED]
- [[cli.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[features_command.h]] - `imports` [EXTRACTED]
- [[fgfingerprint.h]] - `imports` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[fgsimulate.h]] - `imports` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[html_text()]] - `contains` [EXTRACTED]
- [[index_page()]] - `contains` [EXTRACTED]
- [[inspect()]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[probe.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[run()_4]] - `contains` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[version.h]] - `imports` [EXTRACTED]
- [[view()]] - `contains` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344