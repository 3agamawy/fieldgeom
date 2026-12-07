---
source_file: "apps/fg/fingerprint.cpp"
type: "code"
community: "Community 40"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# fg/fingerprint.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/fingerprint.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/fingerprint.cpp) · 138 lines

Recent commits:

- 2026-12-07 · `8a876e34` · fg fingerprint

> [!abstract]- Full source (138 lines)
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
>
> namespace fg::cli {
> namespace {
>
> const char* const kUsage =
>     "usage: fg fingerprint <file>... [--equation] [--check]\n"
>     "The fingerprint of every solid of a STEP file: a code that stays the same when the part is\n"
>     "moved or turned, and changes when the part does.\n"
>     "--equation also prints the equation of its field. --check moves and turns each solid five\n"
>     "times, and holds the equation against the engine at 200 points.\n";
>
> std::string short_number(double v) {
>   char buffer[40];
>   const auto end =
>       std::to_chars(buffer, buffer + sizeof buffer, v, std::chars_format::general, 3).ptr;
>   return std::string(buffer, end);
> }
>
> // One line. Empty when everything holds and `worst` is the largest difference, in mm.
> std::string check(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set,
>                   const brep::Fingerprint& print, double& worst) {
>   std::mt19937_64 rng(1);
>   const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
>   for (int i = 0; i < 5; ++i) {
>     Frame3 f;
>     double skew = 0.0;
>     while (!make_frame({1000.0 * any(), 1000.0 * any(), 1000.0 * any()}, {any(), any(), any()},
>                        {any(), any(), any()}, f, skew)) {
>     }
>     if (brep::fingerprint(brep::in_frame(model, solid, f), 0).code != print.code) {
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
> int fingerprint(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   std::vector<std::string> files;
>   bool equation = false;
>   bool checking = false;
>   for (std::size_t i = 1; i < args.size(); ++i) {
>     if (args[i] == "--equation") {
>       equation = true;
>     } else if (args[i] == "--check") {
>       checking = true;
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
>     const auto job = engine->load_file(file);
>     const api::JobState state = job->wait();
>     std::string why;
>     if (state != api::JobState::Succeeded) {
>       why = state == api::JobState::Failed ? job->failure() : "cancelled";
>     } else if (job->scene()->import.file.format == "fieldgeom shape") {
>       why = "a shape file has no fingerprint yet, only a STEP file";
>     } else if (job->scene()->solids.empty()) {
>       why = "no solid was read";
>     }
>     if (!why.empty()) {
>       err += "fg fingerprint: " + file + ": " + why + "\n";
>       code = 1;
>       continue;
>     }
>     out += file + "\n";
>     for (const api::SceneSolid& s : job->scene()->solids) {
>       const io::Part& part = job->scene()->import.parts[s.part];
>       const brep::Fingerprint print = brep::fingerprint(part.model, s.solid);
>       out += "  " + print.code + "  " + (part.name.empty() ? "(no name)" : part.name);
>       if (part.model.solids.size() > 1) out += ", solid " + std::to_string(s.solid + 1);
>       if (!print.complete) {
>         out += "  INCOMPLETE: " + print.missing;
>         code = code == 0 ? 2 : code;
>       }
>       if (checking) {
>         double worst = 0.0;
>         const std::string bad = check(part.model, s.solid, *s.set, print, worst);
>         if (!bad.empty()) {
>           out += "  FAILED: " + bad;
>         } else if (print.complete) {
>           out += "  checked, " + short_number(worst) + " mm";
>         } else {
>           out += "  moves checked, the equation not";
>         }
>         code = bad.empty() ? code : 1;
>       }
>       out += "\n";
>       if (equation) out += "\n" + print.equation + "\n";
>     }
>   }
>   return code;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[algorithm]] - `imports` [EXTRACTED]
- [[brepfingerprint.h]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[check_2]] - `imports` [EXTRACTED]
- [[check()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[fgfingerprint.h]] - `imports` [EXTRACTED]
- [[fingerprint()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[short_number()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40