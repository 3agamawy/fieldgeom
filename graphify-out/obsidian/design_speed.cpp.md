---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# design_speed.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/design_speed.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp) · 600 lines

Recent commits:

- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `793ac57d4` · Toolpaths can stay on the GPU, and a test of the GPU alone
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Designs on the GPU by their formulas alone, next to the same designs by their tables and bricks:
// how long until they can be asked, simulated toolpaths a second, and versions of a design a
// second. The table gives the true answers.
//
//   fg_design_speed [--runs n] <design.shape.json> ...
//
// speedtest/run.ps1 compares two GPUs with one line of JSON for each design. First the toolpaths of
// all designs are made. Then, for that many seconds for each design and way, the GPU has nothing to
// wait for: the toolpaths are in its memory, and the processor only starts it again.
//
//   fg_design_speed --gpu <seconds> [--runs n] <design.shape.json> ...
```

> [!abstract]- Full source (600 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Designs on the GPU by their formulas alone, next to the same designs by their tables and bricks:
> // how long until they can be asked, simulated toolpaths a second, and versions of a design a
> // second. The table gives the true answers.
> //
> //   fg_design_speed [--runs n] <design.shape.json> ...
> //
> // speedtest/run.ps1 compares two GPUs with one line of JSON for each design. First the toolpaths of
> // all designs are made. Then, for that many seconds for each design and way, the GPU has nothing to
> // wait for: the toolpaths are in its memory, and the processor only starts it again.
> //
> //   fg_design_speed --gpu <seconds> [--runs n] <design.shape.json> ...
> #include <algorithm>
> #include <atomic>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <cstdlib>
> #include <cstring>
> #include <fstream>
> #include <iterator>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "fieldgeom/boundary/table.h"
> #include "fieldgeom/brep/brick_score.h"
> #include "fieldgeom/compile/formula.h"
> #include "fieldgeom/gpu/brick_engine.h"
> #include "fieldgeom/graph/history.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace {
>
> using Clock = std::chrono::steady_clock;
> using fg::Vec3;
> namespace brick = fg::brep::brick;
>
> constexpr float kTolerance = 0.01F;
> constexpr std::size_t kRaster = 32;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> // A 6 mm ball-nosed tool, 45 mm out of a 24 mm holder.
> std::vector<brick::Ball> tool() {
>   std::vector<brick::Ball> body;
>   for (int i = 0; i < 24; ++i) {
>     body.push_back({0.0F, 0.0F, 3.0F + 1.8F * static_cast<float>(i), 3.0F});
>   }
>   for (int i = 0; i < 8; ++i) {
>     body.push_back({0.0F, 0.0F, 57.0F + 7.5F * static_cast<float>(i), 12.0F});
>   }
>   return body;
> }
>
> // Finishing passes: over a raster the tool comes down along its axis until the tip touches. `tilt`:
> // from all sides, or else all from above, each turned a little further.
> std::vector<brick::Pose> passes(const fg::brep::Bricks& bricks, std::size_t runs, bool tilt,
>                                 unsigned threads) {
>   const fg::Box3 box = bricks.set->info().bounds;
>   const double size = norm(box.hi - box.lo);
>   const Vec3 mid = 0.5 * (box.lo + box.hi);
>   const brick::View view = bricks.view();
>   std::vector<brick::Pose> out(runs * kRaster * kRaster);
>   const auto work = [&](std::size_t thread) {
>     for (std::size_t k = thread; k < runs; k += threads) {
>       const double share = (static_cast<double>(k) + 0.5) / static_cast<double>(runs);
>       const double up = tilt ? 1.0 - share : 1.0;
>       const double turn = 2.399963229728653 * static_cast<double>(k);
>       const double flat = std::sqrt(std::max(0.0, 1.0 - up * up));
>       const Vec3 axis{flat * std::cos(turn), flat * std::sin(turn), up};
>       const Vec3 side = cross(axis, Vec3{-std::sin(turn), std::cos(turn), 0.0});
>       const Vec3 a = (1.0 / norm(side)) * side;
>       const Vec3 b = cross(axis, a);
>       for (std::size_t i = 0; i < kRaster * kRaster; ++i) {
>         const double n = static_cast<double>(kRaster);
>         const double u = (static_cast<double>(i / kRaster) + 0.5) / n - 0.5;
>         const double v = (static_cast<double>(i % kRaster) + 0.5) / n - 0.5;
>         Vec3 p = mid + (0.8 * size * u) * a + (0.8 * size * v) * b + (0.6 * size) * axis;
>         double down = 0.0;
>         for (int hop = 0; hop < 200 && down < 1.1 * size; ++hop) {
>           const brick::Answer at = brick::lookup(view, p.x, p.y, p.z);
>           double far = static_cast<double>(at.value) - 3.0;
>           if (at.state != brick::kCertified) {
>             far = std::max(far, 0.01 * size);
>           }
>           if (far < 1e-3) {
>             break;
>           }
>           p = p - far * axis;
>           down += far;
>         }
>         p = p - 3.0 * axis;  // the body starts at the tip
>         out[k * kRaster * kRaster + i] = {
>             p.x,
>             p.y,
>             p.z,
>             {static_cast<float>(1.0 + axis.z), static_cast<float>(-axis.y),
>              static_cast<float>(axis.x), 0.0F},
>             static_cast<std::uint32_t>(k),
>             0};
>       }
>     }
>   };
>   std::vector<std::thread> pool;
>   for (unsigned t = 1; t < threads; ++t) {
>     pool.emplace_back(work, t);
>   }
>   work(0);
>   for (std::thread& t : pool) {
>     t.join();
>   }
>   return out;
> }
>
> bool fail(const std::string& what, const std::string& why) {
>   std::printf("  %s: %s\n", what.c_str(), why.c_str());
>   return false;
> }
>
> bool check(const std::string& file, std::size_t runs, fg::gpu::BrickEngine& formulas,
>            unsigned threads) {
>   std::printf("%s\n", file.c_str());
>   std::string why;
>   // Ready by the formula.
>   Clock::time_point start = Clock::now();
>   std::ifstream in(file, std::ios::binary);
>   const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
>   fg::graph::Shape shape;
>   fg::Diagnostics diagnostics;
>   if (!fg::graph::from_json(text, shape, diagnostics)) {
>     return fail("the file", "not a design");
>   }
>   const auto program = fg::compile::compile(shape.graph, shape.root).program;
>   fg::compile::Formula formula;
>   if (program == nullptr || !fg::compile::make_formula(*program, formula, why)) {
>     return fail("the formula", why);
>   }
>   const fg::prim::formula::View view = formula.view();
>   if (!formulas.designs(std::span(&view, 1), why)) {
>     return fail("the GPU", why);
>   }
>   const double ready_formula = since(start);
>   // Ready by the table and the bricks, from the program on.
>   start = Clock::now();
>   const fg::boundary::Table table = fg::boundary::build(*program);
>   if (table.solid == nullptr) {
>     return fail("the table", table.why);
>   }
>   const double made_table = since(start);
>   const auto bricks = fg::brep::build_bricks(table.solid, fg::brep::motion_options());
>   const auto tables = fg::brep::brick_tables(*table.solid, fg::brep::motion_options());
>   double built = 0.0;
>   if (bricks == nullptr || tables == nullptr) {
>     return fail("the bricks", "none");
>   }
>   const auto engine = fg::gpu::BrickEngine::build(*tables, built, why);
>   if (engine == nullptr) {
>     return fail("the GPU", why);
>   }
>   std::printf("  ready: formula %.2f ms (%zu shapes), table and bricks %.0f ms\n",
>               1e3 * ready_formula, formula.steps.size(), 1e3 * (made_table + built));
>
>   const std::vector<brick::Ball> body = tool();
>   const fg::brep::Stand stand{table.solid.get(), {}};
>   fg::gpu::BrickEngine* const by_bricks[] = {engine.get()};
>   fg::gpu::BrickEngine* const by_formula[] = {&formulas};
>   bool good = true;
>   for (const bool tilt : {false, true}) {
>     const std::vector<brick::Pose> poses = passes(*bricks, runs, tilt, threads);
>     std::vector<brick::Score> truth(runs);
>     std::vector<brick::Score> said(runs);
>     fg::gpu::ScoreReport slow;
>     fg::gpu::ScoreReport fast;
>     for (int round = 0; round < 2; ++round) {  // the first one also makes room on the GPU
>       if (!fg::gpu::score(by_bricks, std::span(&stand, 1), body, poses, kTolerance, truth, threads,
>                           slow, why) ||
>           !fg::gpu::score(by_formula, {}, body, poses, kTolerance, said, threads, fast, why)) {
>         return fail("the simulations", why);
>       }
>     }
>     start = Clock::now();
>     why = fg::brep::check_poses(body, poses, runs, 1);
>     const double looked = since(start);
>     const brick::Placed alone = brick::placed(bricks->view());
>     const float reach = brick::reach_of(body);
>     std::size_t wrong = 0;
>     std::size_t at_limit = 0;
>     std::size_t hits = 0;
>     std::size_t unsure = 0;
>     std::size_t same = 0;
>     for (std::size_t i = 0; i < runs; ++i) {
>       const brick::Score& t = truth[i];
>       const brick::Score& s = said[i];
>       bool bad =
>           s.at_least > t.clearance + t.bound + 1e-5F || s.clearance + s.bound < t.at_least - 1e-5F;
>       // Where the counts differ, place by place: only one right at the limit may.
>       for (std::size_t k = i * kRaster * kRaster;
>            (s.gouging > t.gouging || s.gouging + s.unsure < t.gouging) &&
>            k < (i + 1) * kRaster * kRaster;
>            ++k) {
>         const auto one = [&](const brick::Placed* solid, const fg::prim::formula::View* design) {
>           return full_score(solid, solid == nullptr ? 0U : 1U, design, body.data(),
>                             static_cast<std::uint32_t>(body.size()), reach, poses[k])
>               .known;
>         };
>         const brick::Score by_formula_here = one(nullptr, &view);
>         const brick::Score true_here = one(&alone, nullptr);
>         if ((by_formula_here.clearance < -kTolerance) != (true_here.clearance < -kTolerance) &&
>             by_formula_here.clearance < brick::kFar) {
>           const bool near = std::fabs(true_here.clearance + kTolerance) <
>                             by_formula_here.bound + true_here.bound + 1e-5F;
>           at_limit += near ? 1 : 0;
>           bad = bad || (!near && by_formula_here.at_least > true_here.clearance + true_here.bound);
>         }
>       }
>       wrong += bad ? 1 : 0;
>       hits += t.gouging;
>       unsure += s.unsure;
>       same += std::fabs(s.clearance - t.clearance) < 2e-3F && s.unsure == 0 ? 1 : 0;
>     }
>     const double n = static_cast<double>(runs);
>     std::printf(
>         "  %s: formula %.0f simulations/s, bricks %.0f. Of %zu places %zu cut in, %zu unsure by "
>         "formula. %zu of %zu simulations fully answered, %zu wrong (%zu places are right at the "
>         "limit). Looking over the places took "
>         "%.0f of %.0f ms\n",
>         tilt ? "from all sides" : "from above", n / fast.seconds, n / slow.seconds, poses.size(),
>         hits, unsure, same, runs, wrong, at_limit, 1e3 * looked, 1e3 * fast.seconds);
>     good = good && wrong == 0;
>   }
>
>   // Versions: every one with another value of the first parameter, each with one simulation.
>   if (shape.graph.params().empty()) {
>     return good;
>   }
>   constexpr std::size_t kVersions = 1000;
>   const fg::graph::Param first = shape.graph.params()[0];
>   std::vector<brick::Pose> poses = passes(*bricks, 16, true, threads);
>   std::vector<brick::Pose> all;
>   for (std::uint32_t k = 0; k < kVersions; ++k) {
>     const std::size_t from = (k % 16) * kRaster * kRaster;
>     for (std::size_t i = 0; i < kRaster * kRaster; ++i) {
>       all.push_back(poses[from + i]);
>       all.back().run = all.back().design = k;
>     }
>   }
>   start = Clock::now();
>   std::vector<fg::compile::Formula> versions(kVersions);
>   std::vector<fg::prim::formula::View> views;
>   for (std::size_t k = 0; k < kVersions; ++k) {
>     fg::graph::Shape version = shape;
>     const fg::graph::Command change = fg::graph::SetParam{
>         first.id, first.value * (1.0 - 0.1 * static_cast<double>(k) / kVersions)};
>     if (!fg::graph::apply(version, std::span(&change, 1), diagnostics)) {
>       return fail("a version", "not possible");
>     }
>     const auto p = fg::compile::compile(version.graph, version.root).program;
>     if (p == nullptr || !fg::compile::make_formula(*p, versions[k], why)) {
>       return fail("a version", why);
>     }
>     views.push_back(versions[k].view());
>   }
>   const double made = since(start);
>   if (!formulas.designs(views, why)) {
>     return fail("the GPU", why);
>   }
>   const double loaded = since(start);
>   std::vector<brick::Score> scores(kVersions);
>   fg::gpu::ScoreReport report;
>   if (!fg::gpu::score(by_formula, {}, body, all, kTolerance, scores, threads, report, why)) {
>     return fail("the versions", why);
>   }
>   std::printf(
>       "  %zu versions of \"%s\": made in %.0f ms on one thread, copied in %.1f ms, simulated in "
>       "%.0f ms: %.0f designs a second\n",
>       kVersions, first.name.c_str(), 1e3 * made, 1e3 * (loaded - made), 1e3 * report.seconds,
>       static_cast<double>(kVersions) / since(start));
>   return good;
> }
>
> // ------------------------------------------------------------------------- two GPUs, two ways
> struct Case {
>   std::string name;
>   fg::graph::Shape shape;
>   fg::compile::Formula formula;
>   fg::boundary::Table table;
>   std::vector<brick::Pose> poses;  // half of the runs from above, half from all sides
> };
>
> std::unique_ptr<fg::gpu::BrickEngine> on_gpu(const fg::boundary::Table& table, std::string& why) {
>   if (table.solid == nullptr) {
>     why = table.why;
>     return nullptr;
>   }
>   const auto tables = fg::brep::brick_tables(*table.solid, fg::brep::motion_options());
>   double built = 0.0;
>   return tables != nullptr ? fg::gpu::BrickEngine::build(*tables, built, why) : nullptr;
> }
>
> bool prepare(const std::string& file, std::size_t runs, unsigned threads, Case& c,
>              std::string& why) {
>   const std::size_t from = file.find_last_of("/\\") + 1;
>   c.name = file.substr(from, file.find(".shape", from) - from);
>   std::ifstream in(file, std::ios::binary);
>   const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
>   fg::Diagnostics diagnostics;
>   why = "not a design";
>   if (!fg::graph::from_json(text, c.shape, diagnostics)) {
>     return false;
>   }
>   const auto program = fg::compile::compile(c.shape.graph, c.shape.root).program;
>   if (program == nullptr || !fg::compile::make_formula(*program, c.formula, why)) {
>     return false;
>   }
>   fg::compile::make_edges(*program, c.formula);
>   c.table = fg::boundary::build(*program);
>   if (c.table.solid == nullptr) {
>     why = c.table.why;
>     return false;
>   }
>   const auto bricks = fg::brep::build_bricks(c.table.solid, fg::brep::motion_options());
>   if (bricks == nullptr) {
>     why = "no bricks";
>     return false;
>   }
>   c.poses = passes(*bricks, runs / 2, false, threads);
>   std::vector<brick::Pose> rest = passes(*bricks, runs - runs / 2, true, threads);
>   for (brick::Pose& p : rest) {
>     p.run += static_cast<std::uint32_t>(runs / 2);
>   }
>   c.poses.insert(c.poses.end(), rest.begin(), rest.end());
>   return true;
> }
>
> // The design on the GPU: by its table in an engine of its own, or by its formula in `formulas`.
> fg::gpu::BrickEngine* load(const Case& c, bool table, fg::gpu::BrickEngine& formulas,
>                            std::unique_ptr<fg::gpu::BrickEngine>& own, std::string& why) {
>   own = nullptr;  // the room first
>   if (table) {
>     own = on_gpu(c.table, why);
>     return own.get();
>   }
>   const fg::prim::formula::View view = c.formula.view();
>   return formulas.designs(std::span(&view, 1), why) ? &formulas : nullptr;
> }
>
> // Simulations a second of the GPU alone.
> double steady(fg::gpu::BrickEngine& engine, const Case& c, std::span<const brick::Ball> body,
>               std::size_t runs, double seconds, std::string& why) {
>   std::size_t done = 0;
>   Clock::time_point start;
>   for (int round = -1; round < 1 || since(start) < seconds; ++round) {
>     if (round == 0) {  // the one before made room
>       start = Clock::now();
>       done = 0;
>     }
>     bool handed = false;
>     const fg::gpu::TakePoses all = [&](std::size_t& first, std::size_t& count) {
>       first = 0;
>       count = handed ? 0 : c.poses.size();
>       handed = true;
>       return count != 0;
>     };
>     std::vector<brick::Score> scores(runs);
>     std::vector<brick::Open> open;
>     if (!engine.score(body, c.poses, kTolerance, all, scores, open, why)) {
>       return 0.0;
>     }
>     done += runs;
>   }
>   return static_cast<double>(done) / since(start);
> }
>
> // Simulations a second when every toolpath is looked over, copied, and settled in full.
> double whole(fg::gpu::BrickEngine& engine, const Case& c, bool table,
>              std::span<const brick::Ball> body, std::vector<brick::Score>& scores, unsigned threads,
>              std::string& why) {
>   const fg::brep::Stand stand{c.table.solid.get(), {}};
>   fg::gpu::BrickEngine* const engines[] = {&engine};
>   // Another span than the one that is on the GPU.
>   const std::vector<brick::Pose> poses = c.poses;
>   std::vector<double> took;
>   for (int round = 0; round < 6; ++round) {
>     fg::gpu::ScoreReport report;
>     if (!fg::gpu::score(engines, std::span(&stand, table ? 1 : 0), body, poses, kTolerance, scores,
>                         threads, report, why)) {
>       return 0.0;
>     }
>     if (round != 0) {
>       took.push_back(report.seconds);
>     }
>   }
>   std::sort(took.begin(), took.end());
>   return static_cast<double>(scores.size()) / took[2];
> }
>
> // Versions of a design a second, each with one simulation. 0: it has no parameter.
> double versions(const Case& c, bool table, std::size_t count, fg::gpu::BrickEngine& by_formula,
>                 std::span<const brick::Ball> body, unsigned threads, std::string& why) {
>   if (c.shape.graph.params().empty()) {
>     return 0.0;
>   }
>   const fg::graph::Param first = c.shape.graph.params()[0];
>   const std::size_t runs = c.poses.size() / (kRaster * kRaster);
>   std::vector<brick::Pose> poses;
>   for (std::uint32_t k = 0; k < count; ++k) {
>     const std::size_t from = (k % runs) * kRaster * kRaster;
>     for (std::size_t i = 0; i < kRaster * kRaster; ++i) {
>       poses.push_back(c.poses[from + i]);
>       poses.back().run = table ? 0U : k;
>       poses.back().design = table ? 0U : k;
>     }
>   }
>   const Clock::time_point start = Clock::now();
>   std::vector<fg::compile::Formula> formulas(count);
>   std::vector<fg::prim::formula::View> views;
>   fg::gpu::ScoreReport report;
>   const auto make = [&](std::size_t k) -> std::shared_ptr<const fg::compile::Program> {
>     fg::graph::Shape version = c.shape;
>     fg::Diagnostics diagnostics;
>     const fg::graph::Command change = fg::graph::SetParam{
>         first.id, first.value * (1.0 - 0.1 * static_cast<double>(k) / static_cast<double>(count))};
>     return fg::graph::apply(version, std::span(&change, 1), diagnostics)
>                ? fg::compile::compile(version.graph, version.root).program
>                : nullptr;
>   };
>   if (!table) {
>     std::atomic<std::size_t> next{0};
>     std::atomic<bool> good{true};
>     std::vector<std::jthread> pool;
>     for (unsigned t = 0; t < std::max(1U, threads); ++t) {
>       pool.emplace_back([&] {
>         for (std::size_t k = next++; k < count; k = next++) {
>           const auto program = make(k);
>           std::string ignored;
>           if (program == nullptr || !fg::compile::make_formula(*program, formulas[k], ignored)) {
>             good = false;
>             return;
>           }
>           fg::compile::make_edges(*program, formulas[k]);
>         }
>       });
>     }
>     pool.clear();
>     if (!good) {
>       why = "a version is not possible";
>       return 0.0;
>     }
>     for (const fg::compile::Formula& f : formulas) {
>       views.push_back(f.view());
>     }
>   }
>   for (std::size_t k = 0; k < count && table; ++k) {
>     const auto program = make(k);
>     if (program == nullptr) {
>       why = "a version is not possible";
>       return 0.0;
>     }
>     const fg::boundary::Table made = fg::boundary::build(*program);
>     const auto engine = on_gpu(made, why);
>     if (engine == nullptr) {
>       return 0.0;
>     }
>     const fg::brep::Stand stand{made.solid.get(), {}};
>     fg::gpu::BrickEngine* const engines[] = {engine.get()};
>     std::vector<brick::Score> score(1);
>     if (!fg::gpu::score(
>             engines, std::span(&stand, 1), body,
>             std::span<const brick::Pose>(poses).subspan(k * kRaster * kRaster, kRaster * kRaster),
>             kTolerance, score, threads, report, why)) {
>       return 0.0;
>     }
>   }
>   if (!table) {
>     fg::gpu::BrickEngine* const engines[] = {&by_formula};
>     std::vector<brick::Score> scores(count);
>     if (!by_formula.designs(views, why) ||
>         !fg::gpu::score(engines, {}, body, poses, kTolerance, scores, threads, report, why)) {
>       return 0.0;
>     }
>   }
>   return static_cast<double>(count) / since(start);
> }
>
> int compare(std::span<const std::string> files, std::size_t runs, double seconds,
>             fg::gpu::BrickEngine& formulas, unsigned threads) {
>   const std::vector<brick::Ball> body = tool();
>   std::vector<Case> cases(files.size());
>   std::string why;
>   const auto stop = [&](const std::string& name) {
>     std::printf("# %s: %s\n", name.c_str(), why.c_str());
>     return 1;
>   };
>   const auto say = [](const char* what) {
>     std::printf("# %s\n", what);
>     std::fflush(stdout);
>   };
>   say("Making the toolpaths. This is the processor's work, and it is not measured.");
>   for (std::size_t i = 0; i < files.size(); ++i) {
>     if (!prepare(files[i], runs, threads, cases[i], why)) {
>       return stop(files[i]);
>     }
>   }
>   struct Row {
>     double gpu[2]{};
>     double all[2]{};
>     double versions[2]{};
>   };
>   std::vector<Row> rows(files.size());
>   std::unique_ptr<fg::gpu::BrickEngine> own;
>   for (const int way : {0, 1}) {
>     say(way == 0 ? "GPU ONLY, OLD METHOD" : "GPU ONLY, NEW METHOD");
>     for (std::size_t i = 0; i < files.size(); ++i) {
>       const Case& c = cases[i];
>       fg::gpu::BrickEngine* const engine = load(c, way == 0, formulas, own, why);
>       if (engine != nullptr && engine->keep(c.poses, why)) {
>         rows[i].gpu[way] = steady(*engine, c, body, runs, seconds, why);
>       }
>       if (rows[i].gpu[way] == 0.0) {
>         return stop(c.name);
>       }
>     }
>   }
>   say("GPU ONLY IS OVER. Now the whole job, with the processor's part.");
>   for (std::size_t i = 0; i < files.size(); ++i) {
>     const Case& c = cases[i];
>     Row& r = rows[i];
>     std::vector<brick::Score> old(runs);
>     std::vector<brick::Score> now(runs);
>     for (const int way : {0, 1}) {
>       fg::gpu::BrickEngine* const engine = load(c, way == 0, formulas, own, why);
>       if (engine != nullptr) {
>         r.all[way] = whole(*engine, c, way == 0, body, way == 0 ? old : now, threads, why);
>       }
>     }
>     if (r.all[0] == 0.0 || r.all[1] == 0.0) {
>       return stop(c.name);
>     }
>     // Both state what they are certain of. That must not exclude each other.
>     std::size_t wrong = 0;
>     std::size_t unsure = 0;
>     for (std::size_t k = 0; k < runs; ++k) {
>       wrong += now[k].at_least > old[k].clearance + old[k].bound + 1e-5F ||
>                        now[k].clearance + now[k].bound < old[k].at_least - 1e-5F
>                    ? 1
>                    : 0;
>       unsure += now[k].unsure;
>     }
>     r.versions[0] = versions(c, true, 5, formulas, body, threads, why);
>     r.versions[1] = versions(c, false, 1000, formulas, body, threads, why);
>     if (!c.shape.graph.params().empty() && (r.versions[0] == 0.0 || r.versions[1] == 0.0)) {
>       return stop(c.name);
>     }
>     std::printf(
>         "{\"name\": \"%s\", \"gpu_old\": %.6g, \"gpu_new\": %.6g, \"all_old\": %.6g, "
>         "\"all_new\": %.6g, \"versions_old\": %.6g, \"versions_new\": %.6g, \"places\": %zu, "
>         "\"unsure\": %zu, \"wrong\": %zu}\n",
>         c.name.c_str(), r.gpu[0], r.gpu[1], r.all[0], r.all[1], r.versions[0], r.versions[1],
>         c.poses.size(), unsure, wrong);
>     std::fflush(stdout);
>   }
>   return 0;
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   std::size_t runs = 2000;
>   double seconds = 0.0;
>   std::vector<std::string> files;
>   for (int i = 1; i < argc; ++i) {
>     if (std::strcmp(argv[i], "--runs") == 0 && i + 1 < argc) {
>       runs = std::max<std::size_t>(1, std::strtoul(argv[++i], nullptr, 10));
>     } else if (std::strcmp(argv[i], "--gpu") == 0 && i + 1 < argc) {
>       seconds = std::strtod(argv[++i], nullptr);
>     } else {
>       files.emplace_back(argv[i]);
>     }
>   }
>   std::string why;
>   const auto engine = fg::gpu::BrickEngine::empty(why);
>   if (engine == nullptr || files.empty()) {
>     std::printf("%s\n", engine == nullptr ? why.c_str() : "which designs?");
>     return 2;
>   }
>   const unsigned threads = std::min(8U, std::max(1U, std::thread::hardware_concurrency()));
>   if (seconds > 0.0) {
>     return compare(files, runs, seconds, *engine, threads);
>   }
>   std::printf("%s\n", engine->device().c_str());
>   bool good = true;
>   for (const std::string& f : files) {
>     good = check(f, runs, *engine, threads) && good;
>   }
>   return good ? 0 : 1;
> }
> ```
<!-- context:end -->

## Connections
- [[Case_2]] - `contains` [EXTRACTED]
- [[Clock_5]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[check()_4]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare()_4]] - `contains` [EXTRACTED]
- [[compileformula.h]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[fail()]] - `contains` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[load()_3]] - `contains` [EXTRACTED]
- [[main()_13]] - `contains` [EXTRACTED]
- [[on_gpu()]] - `contains` [EXTRACTED]
- [[passes()]] - `contains` [EXTRACTED]
- [[prepare()_2]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[since()_8]] - `contains` [EXTRACTED]
- [[steady()]] - `contains` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[tool()_1]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[versions()]] - `contains` [EXTRACTED]
- [[whole()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294