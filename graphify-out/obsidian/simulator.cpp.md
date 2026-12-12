---
source_file: "src/api/simulator.cpp"
type: "code"
community: "Community 92"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_92
---

# simulator.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/simulator.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp) · 435 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (435 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "simulator.h"
>
> #include <algorithm>
> #include <atomic>
> #include <chrono>
> #include <cmath>
> #include <numbers>
> #include <thread>
> #include <utility>
>
> #include "fieldgeom/brep/brick_tree.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/compile/formula.h"
>
> namespace fg::api {
> namespace {
>
> using Clock = std::chrono::steady_clock;
> namespace brick = brep::brick;
>
> // Motions up to this size stay on the card.
> constexpr std::size_t kMostKept = std::size_t{1} << 30;
> // Bricks of one solid, as for distances (gpu_evaluator.cpp).
> constexpr std::uint32_t kMostCells = 500'000;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> // A version of the part, ready for the card.
> struct Version {
>   std::shared_ptr<const compile::Program> program;
>   compile::Formula formula;
>   std::string why;
> };
>
> Version make_version(const Simulation& ask, std::size_t row) {
>   Version out;
>   if (ask.sizes.empty()) {
>     out.program = ask.part->program;
>   } else {
>     std::vector<NewSize> sizes;
>     for (std::size_t i = 0; i < ask.sizes.size(); ++i) {
>       sizes.push_back({ask.sizes[i], ask.values[row * ask.sizes.size() + i]});
>     }
>     const std::shared_ptr<const Scene> scene = changed(*ask.part, sizes, out.why);
>     if (scene == nullptr) return out;
>     out.program = scene->program;
>   }
>   if (compile::make_formula(*out.program, out.formula, out.why)) {
>     compile::make_edges(*out.program, out.formula);
>   }
>   return out;
> }
>
> }  // namespace
>
> bool frame_of(const compile::Placement& place, Frame3& out) {
>   out = {};
>   if (place.identity) return true;
>   if (std::fabs(place.stretch.mid() - 1.0) > 1e-9) return false;
>   const IAffine& a = place.to_local;
>   const auto row = [&a](int i) { return Vec3{a.m[i][0].mid(), a.m[i][1].mid(), a.m[i][2].mid()}; };
>   out.x = row(0);
>   out.y = row(1);
>   out.z = row(2);
>   const Vec3 c{a.c.x.mid(), a.c.y.mid(), a.c.z.mid()};
>   out.origin = -(c.x * out.x + c.y * out.y + c.z * out.z);
>   return true;
> }
>
> bool Simulator::place(const Scene& scene, const Frame3& at, std::uint32_t what,
>                       std::vector<Stands>& all, std::string& why) const {
>   const std::string who =
>       what == 0 ? "the part" : "number " + std::to_string(what) + " of what stands around it";
>   const std::shared_ptr<const compile::Program> program =
>       scene.faces != nullptr ? scene.exact() : scene.program;
>   if (program == nullptr) {
>     why = who + (scene.faces != nullptr ? " has no faces: " + scene.faces->failed()
>                                         : std::string(" has no field"));
>     return false;
>   }
>   for (const compile::Instr& i : program->tape) {
>     if (i.op != compile::Op::Leaf && i.op != compile::Op::Min) {
>       why = who + " is more than solids in their places";
>       return false;
>     }
>   }
>   for (std::uint32_t i = 0; i < program->leaves.size(); ++i) {
>     const compile::Leaf& leaf = program->leaves[i];
>     Frame3 own;
>     if (leaf.kind != compile::LeafKind::FaceSet || !frame_of(leaf.place, own)) {
>       why = who + " is more than solids in their places";
>       return false;
>     }
>     Frame3 in_world = compose(at, own);
>     all.push_back({program, i, what, program->face_sets[leaf.resource].get(), in_world});
>   }
>   return true;
> }
>
> // Every solid that is not ready yet, and then all of them in their places.
> bool Simulator::prepare(const std::vector<Stands>& all, unsigned threads, JobContext& job,
>                         SimulationResult& out, std::string& why) {
>   const int devices = out.devices;
>   const bool same =
>       (devices == 0 || !cards_.empty()) &&
>       std::equal(all.begin(), all.end(), standing_.begin(), standing_.end(),
>                  [](const Stands& a, const Stands& b) { return a.set == b.set && a.at == b.at; });
>   out.solids = all.size();
>   if (same) {
>     standing_ = all;
>     return true;
>   }
>   cards_.clear();  // the room first
>   motions_ = nullptr;
>   standing_.clear();
>   std::map<const brep::FaceSet*, Solid> still;
>   for (const Stands& s : all) {
>     const auto found = solids_.find(s.set);
>     if (found != solids_.end()) still.insert(solids_.extract(found));
>   }
>   solids_ = std::move(still);
>   brep::BrickOptions options = brep::motion_options();
>   options.threads = threads;
>   options.cells = kMostCells;
>   for (std::size_t k = 0; k < all.size(); ++k) {
>     if (solids_.contains(all[k].set)) continue;
>     if (job.cancelled()) return false;
>     job.report("preparing the solids",
>                0.2 * static_cast<double>(k) / static_cast<double>(all.size()));
>     Solid solid;
>     solid.set = all[k].program->face_sets[all[k].program->leaves[all[k].leaf].resource];
>     if (devices == 0) {
>       solid.bricks = brep::build_bricks(solid.set, options);
>       if (solid.bricks != nullptr) solid.slack = solid.bricks->slack;
>     } else if (const auto tables = brep::brick_tables(*solid.set, options)) {
>       solid.slack = tables->plan.slack;
>       for (int d = 0; d < devices; ++d) {
>         double seconds = 0.0;
>         solid.cards.push_back(gpu::BrickEngine::build(*tables, seconds, why, d));
>         if (solid.cards.back() == nullptr) return lose();
>       }
>     }
>     if (solid.bricks == nullptr && solid.cards.empty()) {
>       why = "a solid is not closed, or has a face without a box";
>       return false;
>     }
>     ++out.prepared;
>     solids_.emplace(all[k].set, std::move(solid));
>   }
>   for (int d = 0; d < devices; ++d) {
>     std::vector<std::shared_ptr<gpu::BrickEngine>> solids;
>     std::vector<gpu::Place> places;
>     std::map<const brep::FaceSet*, std::uint32_t> number;
>     for (const Stands& s : all) {
>       const auto [at, fresh] = number.emplace(s.set, static_cast<std::uint32_t>(solids.size()));
>       if (fresh) solids.push_back(solids_.at(s.set).cards[static_cast<std::size_t>(d)]);
>       places.push_back({at->second, s.at, s.set->info().bounds});
>     }
>     cards_.push_back(all.empty() ? gpu::BrickEngine::empty(why, d)
>                                  : gpu::BrickEngine::join(std::move(solids), places, why));
>     if (cards_.back() == nullptr) {
>       return lose();
>     }
>   }
>   standing_ = all;
>   return true;
> }
>
> bool Simulator::run(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
>                     std::string& why) {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   why.clear();
>   lost_ = false;
>   const bool good = simulate(ask, threads, job, out, why);
>   if (lost_) {  // a card that failed once is of no use
>     cards_.clear();
>     solids_.clear();
>     standing_.clear();
>     motions_ = nullptr;
>   }
>   return good;
> }
>
> bool Simulator::simulate(const Simulation& ask, unsigned threads, JobContext& job,
>                          SimulationResult& out, std::string& why) {
>   if (ask.motions == nullptr || ask.motions->poses.empty() || ask.motions->runs == 0) {
>     why = "there are no motions";
>     return false;
>   }
>   if (ask.part == nullptr && ask.around.empty()) {
>     why = "there is nothing to move around";
>     return false;
>   }
>   const bool design = ask.part != nullptr && ask.part->faces != nullptr && !ask.by_faces;
>   const std::size_t width = ask.sizes.size();
>   if (width == 0 ? !ask.values.empty() : (ask.values.empty() || ask.values.size() % width != 0)) {
>     why = "the values are not whole rows, one for each version";
>     return false;
>   }
>   if (width != 0 && !design) {
>     why = "only a design that is held by its formula has versions";
>     return false;
>   }
>   const std::size_t versions = width == 0 ? 1 : ask.values.size() / width;
>   const Motions& motions = *ask.motions;
>   if (versions * motions.runs >= brick::kNoPose ||
>       versions * motions.poses.size() >= brick::kNoPose) {
>     why = "too many poses for one call";
>     return false;
>   }
>   out.versions = static_cast<std::uint32_t>(versions);
>   out.runs = motions.runs;
>   out.devices = gpu_ ? gpu::devices() : 0;
>   if (out.devices == 0)
>     out.why = gpu_ ? "there is no graphics card to use" : "it was not asked for";
>
>   // What stands there.
>   Clock::time_point start = Clock::now();
>   std::vector<Stands> all;
>   for (std::uint32_t k = 0; k < ask.around.size(); ++k) {
>     if (ask.around[k].scene == nullptr) {
>       why = "number " + std::to_string(k + 1) + " of what stands around the part is missing";
>       return false;
>     }
>     if (!place(*ask.around[k].scene, ask.around[k].at, k + 1, all, why)) return false;
>   }
>   if (ask.part != nullptr && !design && !place(*ask.part, Frame3{}, 0, all, why)) return false;
>   if (!prepare(all, threads, job, out, why)) return false;
>   out.preparing = since(start);
>
>   // The versions of the part.
>   start = Clock::now();
>   std::vector<Version> made(design ? versions : 0);
>   std::atomic<std::size_t> next{0};
>   const auto build = [&] {
>     for (std::size_t i = next++; i < made.size() && !job.cancelled(); i = next++) {
>       made[i] = make_version(ask, i);
>     }
>   };
>   std::vector<std::thread> pool;
>   for (std::size_t t = 1; t < std::min<std::size_t>(threads, 1 + made.size() / 8); ++t) {
>     pool.emplace_back(build);
>   }
>   build();
>   for (std::thread& t : pool) t.join();
>   if (job.cancelled()) return false;
>   out.problems.resize(versions);
>   std::vector<std::uint32_t> good;  // the versions that can be built
>   std::vector<prim::formula::View> views;
>   for (std::uint32_t i = 0; i < versions; ++i) {
>     if (design) out.problems[i] = made[i].why;
>     if (!out.problems[i].empty()) continue;
>     good.push_back(i);
>     if (design) views.push_back(made[i].formula.view());
>   }
>   out.building = since(start);
>
>   // The motions.
>   start = Clock::now();
>   brick::Score nothing;
>   nothing.at_least = -brick::kFar;
>   std::vector<std::uint32_t> places(motions.runs);  // of each motion
>   std::vector<brick::Score> scores(good.size() * motions.runs);
>   if (!good.empty()) {
>     const std::uint32_t count = static_cast<std::uint32_t>(good.size());
>     brick::Poses poses(motions.poses, count, motions.runs);
>     if (motions_ != ask.motions) {
>       motions_ = nullptr;
>       why = brep::check_poses(motions.body, motions.poses, motions.runs, 1);
>       if (!why.empty()) return false;
>       if (motions.poses.size() * sizeof(brick::Pose) <= kMostKept) {
>         for (const auto& card : cards_) {
>           if (!card->keep(motions.poses, why)) return lose();
>         }
>         out.copied = !cards_.empty();
>       }
>       motions_ = ask.motions;
>     }
>     poses.looked_over = true;
>     std::vector<brep::Stand> stands;
>     for (const Stands& s : all) stands.push_back({s.set, s.at});
>     const brick::Go go = [&job](double share) {
>       job.report("simulating", 0.2 + 0.8 * share);
>       return !job.cancelled();
>     };
>     if (out.devices == 0) {
>       std::vector<brick::Placed> solids;
>       for (const Stands& s : all) {
>         solids.push_back(
>             brick::placed(solids_.at(s.set).bricks->view(), s.at, s.set->info().bounds));
>       }
>       std::vector<brick::Open> open;
>       brep::score(solids, motions.body, poses, ask.tolerance, scores, open, threads, views, go);
>       if (job.cancelled()) return false;
>       brep::settle(stands, motions.body, poses, ask.tolerance, scores, open, threads);
>     } else {
>       std::vector<gpu::BrickEngine*> cards;
>       for (const auto& card : cards_) {
>         if (!card->designs(views, why)) return lose();
>         cards.push_back(card.get());
>       }
>       gpu::ScoreReport report;
>       if (!gpu::score(cards, stands, motions.body, poses, ask.tolerance, scores, threads, report,
>                       why, go)) {
>         return why.empty() ? false : lose();
>       }
>       out.device = cards_[0]->device();
>     }
>   }
>   out.scoring = since(start);
>
>   // Every pose of a version that cannot be built is unsure.
>   if (good.size() != versions) {
>     for (const brick::Pose& p : motions.poses) ++places[p.run];
>   }
>   out.scores.resize(versions * motions.runs);
>   for (std::size_t i = 0; i < out.scores.size(); ++i) {
>     out.scores[i].score = nothing;
>     out.scores[i].score.unsure = places[i % motions.runs];
>   }
>   double slack = 0.0;  // the gaps of the files
>   for (const Stands& one : all) slack = std::max(slack, solids_.at(one.set).slack);
>   for (std::size_t g = 0; g < good.size(); ++g) {
>     for (std::uint32_t run = 0; run < motions.runs; ++run) {
>       MotionScore& m = out.scores[std::size_t{good[g]} * motions.runs + run];
>       m.score = scores[g * motions.runs + run];
>       brick::Score& s = m.score;
>       s.at_least -= static_cast<float>(slack);
>       if (s.pose == brick::kNoPose) continue;
>       s.pose %= static_cast<std::uint32_t>(motions.poses.size());
>       if (s.solid < all.size()) {
>         const Stands& hit = all[s.solid];
>         m.what = hit.what;
>         s.bound += static_cast<float>(slack);
>         m.patch = compile::patch_of(hit.program->leaves[hit.leaf], s.face);
>       } else {
>         const Version& v = made[good[g]];
>         const compile::Formula::From from = v.formula.source(s.face / 32, s.face % 32);
>         m.patch = compile::patch_of(v.program->leaves[from.leaf], from.face);
>       }
>     }
>   }
>   return true;
> }
>
> // ------------------------------------------------------------------------------------- a tool
> namespace {
>
> // Balls inside a cylinder about z, up to its end and beyond. `foot`: its lower end is seen, so its
> // rim is filled too. Returns how far its side sticks out, above the rim.
> double fill(double radius, double from, double to, double miss, bool foot,
>             std::vector<brick::Ball>& out) {
>   constexpr double kSmaller = 1.0 - 1e-6;  // never larger than the tool by rounding
>   const auto put = [&out](double x, double y, double z, double r) {
>     out.push_back({static_cast<float>(x), static_cast<float>(y), static_cast<float>(z),
>                    static_cast<float>(r * kSmaller)});
>   };
>   const double apart = 2.0 * std::sqrt(miss * (2.0 * radius - miss));
>   const double low = foot ? from + radius : from;
>   const double high = std::max(low, to);
>   const int steps = std::max(1, static_cast<int>(std::ceil((high - low) / apart)));
>   for (int i = 0; i <= steps; ++i) put(0.0, 0.0, low + (high - low) * i / steps, radius);
>   // Rings of smaller and smaller balls that touch the end and the side. Between two rings the end
>   // is r / 2 * (1 - root of the ratio of their radii)^2 away from their balls.
>   const double corner = std::numbers::sqrt2 - 1.0;
>   const auto next = [miss](double r) {
>     const double root = 1.0 - std::sqrt(std::min(1.0, miss / r));
>     return r * std::max(0.5, root * root);
>   };
>   for (double r = next(radius); foot; r = next(r)) {
>     // The side, at an angle from where a ball touches it, is angle^2 * radius * (radius - r) / 2r
>     // away from that ball.
>     const double angle = std::sqrt(miss * (2.0 * r - std::min(miss, r)) / (radius * (radius - r)));
>     const int count = std::max(3, static_cast<int>(std::ceil(std::numbers::pi / angle)));
>     for (int i = 0; i < count; ++i) {
>       const double turn = 2.0 * std::numbers::pi * i / count;
>       put((radius - r) * std::cos(turn), (radius - r) * std::sin(turn), from + r, r);
>     }
>     if (corner * r <= miss) break;
>   }
>   return hypot2(radius, 0.5 * (high - low) / steps) - radius * (kSmaller - 1e-6);
> }
>
> }  // namespace
>
> ToolBalls balls(const BallNoseTool& tool) {
>   ToolBalls out;
>   const double r = tool.radius;
>   const double big = tool.holder_radius;
>   if (!(r > 0.0) || !(tool.length >= r) || !(tool.miss > 0.0) || !(tool.holder_miss > 0.0) ||
>       !(r + tool.length + std::abs(big) + std::abs(tool.holder_length) < 1e6)) {
>     return out;
>   }
>   // The first ball is the nose.
>   out.miss = fill(r, r, tool.length, std::min(tool.miss, 0.5 * r), false, out.balls);
>   out.holder = static_cast<std::uint32_t>(out.balls.size());
>   if (!(big >= r && tool.holder_length >= r)) return out;
>   double most = fill(big, tool.length, tool.length + tool.holder_length,
>                      std::min(tool.holder_miss, 0.5 * big), true, out.balls);
>
>   // The foot and the rim are looked at all over. Between the looks it is no more than the way
>   // there.
>   constexpr int kTurns = 360;
>   constexpr int kSteps = 60;
>   const double up = std::min(big, tool.holder_length) / kSteps;
>   const double in = (big - r) / kSteps;
>   const double between = 0.5 * hypot2(2.0 * std::numbers::pi / kTurns * big, std::max(up, in));
>   const auto look = [&](double x, double y, double z) {
>     double least = 1e30;
>     for (std::size_t i = out.holder; i < out.balls.size(); ++i) {
>       const brick::Ball& b = out.balls[i];
>       least = std::min(least, norm(Vec3{x - b.x, y - b.y, z - b.z}) - b.radius);
>     }
>     most = std::max(most, least + between);
>   };
>   for (int t = 0; t < kTurns; ++t) {
>     const double c = std::cos(2.0 * std::numbers::pi * t / kTurns);
>     const double s = std::sin(2.0 * std::numbers::pi * t / kTurns);
>     for (int i = 0; i <= kSteps; ++i) {
>       look(big * c, big * s, tool.length + i * up);
>       look((r + i * in) * c, (r + i * in) * s, tool.length);
>     }
>   }
>   out.larger = std::max(0.0, most - out.miss);
>   for (std::size_t i = out.holder; i < out.balls.size(); ++i) {
>     out.balls[i].radius += static_cast<float>(out.larger + 1e-6 * big);
>   }
>   out.larger += 2e-6 * big;
>   return out;
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[dot-place()]] - `contains` [EXTRACTED]
- [[dot-prepare()]] - `contains` [EXTRACTED]
- [[dot-run()_1]] - `contains` [EXTRACTED]
- [[dot-simulate()_1]] - `contains` [EXTRACTED]
- [[Clock_16]] - `contains` [EXTRACTED]
- [[Formula_12]] - `imports` [EXTRACTED]
- [[Numbers_3]] - `imports` [EXTRACTED]
- [[Version_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[balls()]] - `contains` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[fill()]] - `contains` [EXTRACTED]
- [[frame_of()_2]] - `contains` [EXTRACTED]
- [[make_version()]] - `contains` [EXTRACTED]
- [[simulator.h]] - `imports` [EXTRACTED]
- [[since()_6]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_92