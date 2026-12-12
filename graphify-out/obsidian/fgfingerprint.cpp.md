---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# fg/fingerprint.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/fingerprint.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp) · 197 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-07 · `a98fbe217` · fg fingerprint and fg view: the formula of a shape file
- 2026-12-07 · `8a876e348` · fg fingerprint

> [!abstract]- Full source (197 lines)
> ```cpp
> #include "fingerprint.h"
>
> #include <algorithm>
> #include <charconv>
> #include <cmath>
> #include <random>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/fingerprint.h"
> #include "fieldgeom/graph/fingerprint.h"
> #include "fieldgeom/graph/graph.h"
> #include "model.h"
>
> namespace fg::cli {
> namespace {
>
> const char* const kUsage =
>     "usage: fg fingerprint <file>... [--equation] [--check] [--set <name>=<value>]\n"
>     "The fingerprint of a shape file, or of every solid of a STEP file: a code that stays the "
>     "same\n"
>     "when the part is moved or turned, and changes when the part does.\n"
>     "--equation also prints the equation of its field. --check moves and turns each part five\n"
>     "times. For a solid it also holds the equation against the engine at 200 points.\n"
>     "--set gives a parameter of a shape file a new value. The file is not written.\n";
>
> std::string short_number(double v) {
>   char buffer[40];
>   const auto end =
>       std::to_chars(buffer, buffer + sizeof buffer, v, std::chars_format::general, 3).ptr;
>   return std::string(buffer, end);
> }
>
> Frame3 any_place(std::mt19937_64& rng) {
>   const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
>   Frame3 f;
>   double skew = 0.0;
>   while (!make_frame({1000.0 * any(), 1000.0 * any(), 1000.0 * any()}, {any(), any(), any()},
>                      {any(), any(), any()}, f, skew)) {
>   }
>   return f;
> }
>
> // A part that was designed here.
> int shape(const api::Scene& scene, bool equation, bool checking, std::string& out) {
>   const graph::Fingerprint print = graph::fingerprint(scene.graph, scene.root);
>   out += "  " + (print.code.empty() ? std::string("(no code)") : print.code);
>   int code = print.complete ? 0 : 2;
>   if (!print.complete) out += "  INCOMPLETE: " + print.missing;
>   if (checking && print.complete) {
>     std::mt19937_64 rng(1);
>     bool same = true;
>     for (int i = 0; i < 5; ++i) {
>       const Frame3 f = any_place(rng);
>       graph::Graph moved = scene.graph;
>       const graph::NodeId at = moved.add(graph::Kind::Transform, {scene.root},
>                                          {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z,
>                                           f.y.x, f.y.y, f.y.z, f.z.x, f.z.y, f.z.z});
>       // Twice the same size, half the size again: the move goes down into every piece.
>       const graph::NodeId twice = moved.add(graph::Kind::Scale, {at}, {2.0});
>       const graph::NodeId again = moved.add(graph::Kind::Scale, {twice}, {0.5});
>       same = same && graph::fingerprint(moved, at).code == print.code &&
>              graph::fingerprint(moved, again).code == print.code;
>     }
>     out += same ? "  moves checked" : "  FAILED: another code after a move";
>     code = same ? code : 1;
>   }
>   out += "\n";
>   if (equation && !print.formula.empty()) {
>     out += "\n" + print.formula;
>     if (!print.place.empty()) out += "# The part is " + print.place + ".\n";
>     out += "\n";
>   }
>   return code;
> }
>
> // One line. Empty when everything holds and `worst` is the largest difference, in mm.
> std::string check(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set,
>                   const brep::Fingerprint& print, double& worst) {
>   std::mt19937_64 rng(1);
>   const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
>   for (int i = 0; i < 5; ++i) {
>     if (brep::fingerprint(brep::in_frame(model, solid, any_place(rng)), 0).code != print.code) {
>       return "another code after a move";
>     }
>   }
>   if (!print.complete) return {};
>   brep::Model read;
>   std::string why;
>   if (!brep::read_equation(print.equation, read, why)) return "the equation: " + why;
>   Diagnostics found;
>   const brep::ModelCheck checked = brep::check(read, -1.0, found);
>   const auto equation = brep::FaceSet::build(read, 0, checked.solids[0].measured_tolerance, found);
>   const Box3 box = set.info().bounds;
>   const Vec3 size = box.hi - box.lo;
>   int held = 0;
>   for (int i = 0; i < 200; ++i) {
>     const Vec3 p = 0.5 * (box.lo + box.hi) +
>                    Vec3{0.8 * size.x * any(), 0.8 * size.y * any(), 0.8 * size.z * any()};
>     const brep::FaceSetSample a = set.eval(p);
>     const brep::FaceSetSample b = equation->eval(to_local(print.frame, p));
>     if (!a.lower_ok || !a.upper_ok) continue;
>     if (!b.lower_ok || !b.upper_ok) return "the equation has no distance where the engine has one";
>     worst = std::max(worst, std::fabs(a.value.mid() - b.value.mid()));
>     ++held;
>   }
>   if (held == 0) return "the engine has no distance to hold the equation against";
>   return worst <= 1e-3 ? std::string() : "the equation is off by " + short_number(worst) + " mm";
> }
>
> }  // namespace
>
> int fingerprint_lines(const api::Scene& scene, bool equation, bool checking, std::string& out) {
>   if (scene.import.file.format == "fieldgeom shape") return shape(scene, equation, checking, out);
>   int code = 0;
>   for (const api::SceneSolid& s : scene.solids) {
>     const io::Part& part = scene.import.parts[s.part];
>     const brep::Fingerprint print = brep::fingerprint(part.model, s.solid);
>     out += "  " + print.code + "  " + (part.name.empty() ? "(no name)" : part.name);
>     if (part.model.solids.size() > 1) out += ", solid " + std::to_string(s.solid + 1);
>     if (!print.complete) {
>       out += "  INCOMPLETE: " + print.missing;
>       code = code == 0 ? 2 : code;
>     }
>     if (checking) {
>       double worst = 0.0;
>       const std::string bad = check(part.model, s.solid, *s.set, print, worst);
>       if (!bad.empty()) {
>         out += "  FAILED: " + bad;
>       } else if (print.complete) {
>         out += "  checked, " + short_number(worst) + " mm";
>       } else {
>         out += "  moves checked, the equation not";
>       }
>       code = bad.empty() ? code : 1;
>     }
>     out += "\n";
>     if (equation) out += "\n" + print.equation + "\n";
>   }
>   return code;
> }
>
> int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   std::vector<std::string> files;
>   std::vector<std::string> sets;
>   bool equation = false;
>   bool checking = false;
>   for (std::size_t i = 1; i < args.size(); ++i) {
>     if (args[i] == "--equation") {
>       equation = true;
>     } else if (args[i] == "--check") {
>       checking = true;
>     } else if (args[i] == "--set" && i + 1 < args.size()) {
>       sets.push_back(args[++i]);
>     } else if (!args[i].starts_with("--")) {
>       files.push_back(args[i]);
>     } else {
>       err += "fg fingerprint: unexpected \"" + args[i] + "\"\n" + kUsage;
>       return 1;
>     }
>   }
>   if (files.empty()) {
>     err += std::string("fg fingerprint: no file given\n") + kUsage;
>     return 1;
>   }
>   const auto engine = api::Engine::create();
>   int code = 0;
>   for (const std::string& file : files) {
>     const Model model = load_model(*engine, file, sets, "fg fingerprint", err);
>     if (model.scene == nullptr) {
>       code = 1;
>       continue;
>     }
>     const bool is_shape = model.scene->import.file.format == "fieldgeom shape";
>     std::string why;
>     if (is_shape && model.scene->program == nullptr) {
>       why = "the shape has no field";
>       for (const Diagnostic& d : model.scene->diagnostics.items()) {
>         if (d.severity == Severity::Error) why = d.code + ": " + d.message;
>       }
>     } else if (!is_shape && model.scene->solids.empty()) {
>       why = "no solid was read";
>     }
>     if (!why.empty()) {
>       err += "fg fingerprint: " + file + ": " + why + "\n";
>       code = 1;
>       continue;
>     }
>     out += file + "\n";
>     const int got = fingerprint_lines(*model.scene, equation, checking, out);
>     code = got == 1 || code == 0 ? got : code;
>   }
>   return code;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[any_place()_1]] - `contains` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[check()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[fgfingerprint.h]] - `imports` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[fingerprint()_1]] - `contains` [EXTRACTED]
- [[fingerprint_lines()]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[shape()]] - `contains` [EXTRACTED]
- [[short_number()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225