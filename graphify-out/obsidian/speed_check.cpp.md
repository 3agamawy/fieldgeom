---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# speed_check.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/speed_check.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp) · 678 lines

Recent commits:

- 2026-12-10 · `fac9377f3` · bricks check: take off the gaps that the reference really added
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards
- 2026-12-07 · `77440ce1b` · bench: fg_speed_check times the build on both, and compares the bits
- 2026-12-07 · `986ce8b68` · bench: fg_speed_check, the graphics card against all cores at the same error

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The graphics card speed check (docs/specs/STEP4.md): one imported solid, the same points through
//
//   the reference     float64 intervals, one thread and all threads
//   the bricks        float32 on the processor, one thread and all threads
//   the bricks        float32 on the graphics card
//
// The bricks and the card are compared at the same error bound, because they are the same
// arithmetic. A point they cannot answer within the bound goes to the reference on all threads,
// and that time counts against them.
//
//   fg_speed_check [--points n] [--check n] [--entries n] [--worth x] [--deepest n]
//                  [--only-build] [--show-gaps] [--near] [--threads n] [--reference n] <file.stp>
//                  ...
```

> [!abstract]- Full source (678 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The graphics card speed check (docs/specs/STEP4.md): one imported solid, the same points through
> //
> //   the reference     float64 intervals, one thread and all threads
> //   the bricks        float32 on the processor, one thread and all threads
> //   the bricks        float32 on the graphics card
> //
> // The bricks and the card are compared at the same error bound, because they are the same
> // arithmetic. A point they cannot answer within the bound goes to the reference on all threads,
> // and that time counts against them.
> //
> //   fg_speed_check [--points n] [--check n] [--entries n] [--worth x] [--deepest n]
> //                  [--only-build] [--show-gaps] [--near] [--threads n] [--reference n] <file.stp>
> //                  ...
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <cstdlib>
> #include <cstring>
> #include <memory>
> #include <random>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace {
>
> using Clock = std::chrono::steady_clock;
> using fg::Vec3;
> using fg::brep::FaceSet;
> using fg::brep::FaceSetSample;
> namespace brick = fg::brep::brick;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> template <class Work>
> double timed(unsigned threads, std::size_t n, const Work& work) {
>   const Clock::time_point start = Clock::now();
>   std::vector<std::thread> pool;
>   const auto part = [&](std::size_t k) {
>     for (std::size_t i = k; i < n; i += threads) {
>       work(i);
>     }
>   };
>   for (unsigned k = 1; k < threads; ++k) {
>     pool.emplace_back(part, k);
>   }
>   part(0);
>   for (std::thread& t : pool) {
>     t.join();
>   }
>   return since(start);
> }
>
> // Points in the box of the solid and a fifth of its size around it: anywhere, or as the pixels of
> // one slice after another.
> std::vector<Vec3> make_points(const fg::Box3& box, std::size_t n, bool slices) {
>   const Vec3 size = box.hi - box.lo;
>   const double more = 0.2 * std::max({size.x, size.y, size.z});
>   const Vec3 lo = box.lo - Vec3{more, more, more};
>   const Vec3 span = size + Vec3{2.0 * more, 2.0 * more, 2.0 * more};
>   std::vector<Vec3> out(n);
>   std::mt19937_64 rng(0x5eed'0004);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   constexpr std::size_t kWide = 1024;
>   const std::size_t layers = (n + kWide * kWide - 1) / (kWide * kWide);
>   for (std::size_t i = 0; i < n; ++i) {
>     if (slices) {
>       const auto x = static_cast<double>(i % kWide);
>       const auto y = static_cast<double>(i / kWide % kWide);
>       const auto z = static_cast<double>(i / (kWide * kWide));
>       out[i] = {lo.x + span.x * (x + 0.5) / kWide, lo.y + span.y * (y + 0.5) / kWide,
>                 lo.z + span.z * (z + 0.5) / static_cast<double>(layers)};
>     } else {
>       const double x = unit();
>       const double y = unit();
>       out[i] = {lo.x + span.x * x, lo.y + span.y * y, lo.z + span.z * unit()};
>     }
>   }
>   return out;
> }
>
> // Points within 1 mm of the faces, on both sides.
> std::vector<Vec3> near_points(const fg::brep::Bricks& bricks, const fg::Box3& box, std::size_t n,
>                               unsigned threads) {
>   std::vector<Vec3> out = make_points(box, n, false);
>   std::vector<brick::Answer> at(n);
>   evaluate(bricks, out, at, threads);
>   std::mt19937_64 rng(0x5eed'0005);
>   for (std::size_t i = 0; i < n; ++i) {
>     const brick::Answer& a = at[i];
>     if (a.state == brick::kCertified) {
>       const double to = static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0 - a.value;
>       out[i] = out[i] + to * Vec3{a.gx, a.gy, a.gz};
>     }
>   }
>   return out;
> }
>
> // Everything the brick of a point lists, and what each entry says about the point.
> void dump(const fg::brep::Bricks& bricks, const Vec3& at) {
>   const brick::View view = bricks.view();
>   const std::uint32_t index = brick::cell_at(view, at.x, at.y, at.z);
>   if (index == brick::kNoCell) {
>     return;
>   }
>   const brick::Cell& cell = view.cells[index];
>   std::printf("        its brick: centre (%.4f, %.4f, %.4f), side %u, %u entries, error %.3g\n",
>               cell.x, cell.y, cell.z, cell.side, cell.count, static_cast<double>(cell.error));
>   if (cell.side == brick::kAllRedo) {
>     return;
>   }
>   const brick::V3 p{static_cast<float>(at.x - cell.x), static_cast<float>(at.y - cell.y),
>                     static_cast<float>(at.z - cell.z)};
>   const float* v = view.words + cell.first;
>   for (std::uint32_t i = 0; i < cell.count; ++i) {
>     const std::uint32_t head = brick::word(v);
>     const std::uint32_t kind = head & 15U;
>     const std::uint32_t face = brick::word(v + 1);
>     if (kind <= brick::kTorus) {
>       const std::uint32_t voting = brick::word(v + 2);
>       const float* numbers = v + 3;
>       const float* votes = numbers + brick::size_of_face(kind);
>       v = votes + voting;
>       const brick::FootF f = brick::foot_of(head, numbers, p);
>       const int told = voting != 0U ? brick::vote(head, votes, p, f, view.allow) : -1;
>       std::printf("        face %u kind %u: off %.6f valid %d, %u votes say %d\n", face, kind,
>                   static_cast<double>(f.off), f.valid ? 1 : 0, head >> 16, told);
>     } else if (kind == brick::kPatch) {
>       v += 9;
>       std::printf("        face %u: a part of a freeform face\n", face);
>     } else {
>       const brick::Near n = brick::nearby(head, v + 2, p);
>       v += 2 + brick::size_of(head);
>       std::printf("        face %u kind %u flags %u: distance %.6f w %.4g\n", face, kind,
>                   (head >> 4) & 63U, static_cast<double>(n.dist), static_cast<double>(n.w));
>     }
>   }
> }
>
> // Why the votes of the nearest face that could not tell could not: what the piece of its boundary
> // nearest to the foot is.
> enum VoteWhy { kVoteBox, kVoteFoot, kVoteCorner, kVoteLink, kVoteLine, kVoteArc, kVoteWhys };
> int why_unsure(const brick::View& view, const Vec3& at) {
>   const std::uint32_t index = brick::cell_at(view, at.x, at.y, at.z);
>   if (index == brick::kNoCell || view.cells[index].side == brick::kAllRedo) {
>     return -1;
>   }
>   const brick::Cell& cell = view.cells[index];
>   const brick::V3 p{static_cast<float>(at.x - cell.x), static_cast<float>(at.y - cell.y),
>                     static_cast<float>(at.z - cell.z)};
>   const float* v = view.words + cell.first;
>   float least = brick::kFar;
>   int why = -1;
>   for (std::uint32_t i = 0; i < cell.count; ++i) {
>     const std::uint32_t head = brick::word(v);
>     const std::uint32_t kind = head & 15U;
>     if (kind > brick::kTorus) {
>       v += kind == brick::kPatch ? 9 : 2 + brick::size_of(head);
>       continue;
>     }
>     const std::uint32_t voting = brick::word(v + 2);
>     const float* numbers = v + 3;
>     const float* votes = numbers + brick::size_of_face(kind);
>     v = votes + voting;
>     const brick::FootF f = brick::foot_of(head, numbers, p);
>     if (voting == 0U || !f.valid || brick::size(f.off) >= least ||
>         brick::vote(head, votes, p, f, view.allow) != brick::kUnsure) {
>       continue;
>     }
>     least = brick::size(f.off);
>     const float tau = votes[0] + votes[1] * f.stretch;
>     const brick::V3 q = (p - f.off * f.n) - brick::v3(votes + 2);
>     const float* w = votes + 5;
>     float best = brick::kFar;
>     for (std::uint32_t k = head >> 16; k > 0; --k) {
>       const std::uint32_t h = brick::word(w);
>       const brick::Near n = brick::nearby(h, w + 1, q);
>       if (n.dist < best) {
>         best = n.dist;
>         const std::uint32_t piece = h & 15U;
>         why = piece == brick::kRedo              ? kVoteBox
>               : tau > 0.25F * best               ? kVoteFoot
>               : piece == brick::kPoint           ? kVoteCorner
>               : ((h >> 4) & brick::kLoose) != 0U ? kVoteLink
>               : piece == brick::kLine            ? kVoteLine
>                                                  : kVoteArc;
>       }
>       w += 1 + brick::size_of(h);
>     }
>   }
>   return why;
> }
>
> // Simulations: each run is a finishing pass over the part with a ball-nosed tool, seen from another
> // side. At each place of a raster the tool comes down along its axis until it touches. The score
> // tells whether the shank or the holder hits the part.
> struct Runs {
>   std::vector<brick::Ball> body;
>   std::vector<brick::Pose> poses;
>   std::vector<brick::Score> scores;
> };
> Runs make_runs(const fg::brep::Bricks& bricks, std::size_t runs, std::size_t raster,
>                unsigned threads) {
>   Runs out;
>   const fg::Box3 box = bricks.set->info().bounds;
>   const double size = norm(box.hi - box.lo);
>   const Vec3 mid = 0.5 * (box.lo + box.hi);
>   // A 6 mm tool for a part of 100 mm, 7.5 diameters out of a holder 4 times as thick.
>   const double r = 0.03 * size;
>   const auto add = [&](double up, double radius) {
>     out.body.push_back({0.0F, 0.0F, static_cast<float>(up), static_cast<float>(radius)});
>   };
>   for (int i = 0; i < 24; ++i) {
>     add(r * (1.0 + 0.6 * i), r);
>   }
>   for (int i = 0; i < 8; ++i) {
>     add(r * (19.0 + 2.5 * i), 4.0 * r);
>   }
>   out.scores.resize(runs);
>   out.poses.resize(runs * raster * raster);
>   const brick::View view = bricks.view();
>   timed(threads, runs, [&](std::size_t k) {
>     // The sides are spread evenly over the upper half of a sphere.
>     const double up = 1.0 - (static_cast<double>(k) + 0.5) / static_cast<double>(runs);
>     const double turn = 2.399963229728653 * static_cast<double>(k);
>     const double flat = std::sqrt(1.0 - up * up);
>     const Vec3 axis{flat * std::cos(turn), flat * std::sin(turn), up};
>     // The turn that takes z to the axis.
>     const double q[4] = {1.0 + axis.z, -axis.y, axis.x, 0.0};
>     const Vec3 side =
>         cross(axis, std::fabs(axis.x) < 0.7 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0});
>     const Vec3 a = (1.0 / norm(side)) * side;
>     const Vec3 b = cross(axis, a);
>     for (std::size_t i = 0; i < raster * raster; ++i) {
>       const double u = (static_cast<double>(i / raster) + 0.5) / static_cast<double>(raster) - 0.5;
>       const double v = (static_cast<double>(i % raster) + 0.5) / static_cast<double>(raster) - 0.5;
>       Vec3 p = mid + (0.7 * size * u) * a + (0.7 * size * v) * b + (0.6 * size) * axis;
>       double down = 0.0;
>       for (int hop = 0; hop < 64 && down < 1.2 * size; ++hop) {
>         const brick::Answer at = brick::lookup(view, p.x, p.y, p.z);
>         double far = static_cast<double>(at.value) - r;
>         if (at.state != brick::kCertified) {
>           far = std::max(far, 0.01 * size);
>         }
>         if (far < 1e-3) {
>           break;
>         }
>         p = p - far * axis;
>         down += far;
>       }
>       p = p - r * axis;  // the body starts at the tip
>       out.poses[k * raster * raster + i] = {
>           p.x,
>           p.y,
>           p.z,
>           {static_cast<float>(q[0]), static_cast<float>(q[1]), static_cast<float>(q[2]), 0.0F},
>           static_cast<std::uint32_t>(k),
>           0};
>     }
>   });
>   return out;
> }
>
> bool simulate(const std::shared_ptr<const FaceSet>& set, fg::brep::BrickOptions options,
>               std::size_t runs, std::size_t raster, unsigned threads) {
>   constexpr float kTolerance = 0.01F;
>   options.margin = fg::brep::motion_options().margin;
>   options.far_error = fg::brep::motion_options().far_error;
>   const Clock::time_point start = Clock::now();
>   const auto bricks = build_bricks(set, options);
>   const double build = since(start);
>   if (bricks == nullptr) {
>     return true;
>   }
>   Runs r = make_runs(*bricks, runs, raster, threads);
>   const double balls = static_cast<double>(r.body.size() * r.poses.size());
>   std::printf(
>       "  %zu simulations of %zu tool places, %zu balls: %.0f million distances. %.1f MB of "
>       "bricks, built in %.2f s\n",
>       runs, raster * raster, r.body.size(), balls / 1e6, bricks->bytes() / 1048576.0, build);
>   std::vector<brick::Open> open;
>   std::size_t asked = 0;
>   const double here = timed(1, 1, [&](std::size_t) {
>     score(*bricks, r.body, r.poses, kTolerance, r.scores, open, threads);
>     asked = settle(*set, r.body, r.poses, kTolerance, r.scores, open, threads);
>   });
>   std::printf("    processor, %u threads  %9.1f simulations/s  %8.1f million distances/s\n",
>               threads, static_cast<double>(runs) / here, balls / here / 1e6);
>   std::vector<std::unique_ptr<fg::gpu::BrickEngine>> cards;
>   std::vector<fg::gpu::BrickEngine*> all;
>   std::string why;
>   for (int device = 0; device < fg::gpu::devices(); ++device) {
>     cards.push_back(fg::gpu::BrickEngine::create(*bricks, why, device));
>     if (cards.back() == nullptr) {
>       std::printf("    card %d: %s\n", device, why.c_str());
>       return false;
>     }
>     all.push_back(cards.back().get());
>   }
>   if (all.empty()) {
>     return true;
>   }
>   std::vector<brick::Score> there(runs);
>   fg::gpu::ScoreReport report;
>   for (int round = 0; round < 2; ++round) {  // the first one also makes room on the card
>     const fg::brep::Stand alone{&*set, {}};
>     if (!fg::gpu::score(all, std::span(&alone, 1), r.body, r.poses, kTolerance, there, threads,
>                         report, why)) {
>       std::printf("    failed: %s\n", why.c_str());
>       return false;
>     }
>   }
>   std::size_t different = 0;
>   std::size_t hit = 0;
>   std::size_t wide = 0;
>   for (std::size_t i = 0; i < runs; ++i) {
>     different += std::memcmp(&r.scores[i], &there[i], sizeof(brick::Score)) != 0 ? 1 : 0;
>     hit += there[i].gouging != 0 ? 1 : 0;
>     wide += there[i].at_least < there[i].clearance - 2e-3F ? 1 : 0;
>   }
>   std::printf(
>       "    %zu card(s)              %9.1f simulations/s  %8.1f million distances/s  %.1fx, "
>       "different scores %zu\n",
>       all.size(), static_cast<double>(runs) / report.seconds, balls / report.seconds / 1e6,
>       here / report.seconds, different);
>   std::printf(
>       "    of %.3f s, %.3f s asking the reference: %zu of %zu open poses (processor: %zu). "
>       "%zu simulations hit the part, %zu have a wide answer\n",
>       report.seconds, report.settling, report.asked, report.open, asked, hit, wide);
>   return different == 0;
> }
>
> struct Settings {
>   std::size_t runs = 0;  // more than none: only simulations
>   std::size_t raster = 32;
>   std::size_t points = 16'000'000;
>   std::size_t check = 1'000'000;
>   std::size_t reference = 200'000;  // points that time the reference
>   unsigned threads = std::max(1U, std::thread::hardware_concurrency());
>   bool near = false;  // also points near the faces
>   bool only_build = false;
>   bool show_gaps = false;  // also print the points that are right only within the file's gaps
>   fg::brep::BrickOptions bricks;
> };
>
> bool run(const std::string& file, const Settings& settings) {
>   const unsigned threads = settings.threads;
>   const auto engine = fg::api::Engine::create();
>   const Clock::time_point opened = Clock::now();
>   const auto load = engine->load_file(file);
>   const auto name = file.substr(file.find_last_of("/\\") + 1);
>   if (load->wait() != fg::api::JobState::Succeeded || load->scene() == nullptr ||
>       load->scene()->solids.empty()) {
>     std::printf("%s: no solid (%s)\n", name.c_str(), load->failure().c_str());
>     return false;
>   }
>   const double reading = since(opened);
>   const std::shared_ptr<const FaceSet> set = load->scene()->solids[0].set;
>   const fg::brep::FaceSetInfo& info = set->info();
>   std::printf("\n%s: %zu solid(s), the first has %u faces, %u of them not evaluated\n",
>               name.c_str(), load->scene()->solids.size(), info.faces, info.bound_only);
>
>   fg::brep::BrickOptions options = settings.bricks;
>   options.threads = threads;
>   if (settings.runs != 0) {
>     return simulate(set, options, settings.runs, settings.raster, threads);
>   }
>   const Clock::time_point first = Clock::now();
>   const auto tables = brick_tables(*set, options);
>   const double filling = since(first);
>   const Clock::time_point start = Clock::now();
>   const std::shared_ptr<const fg::brep::Bricks> bricks = build_bricks(set, options);
>   if (bricks == nullptr) {
>     std::printf("  the solid has no field to cut up\n");
>     return false;
>   }
>   const double took = since(start) - filling;
>   std::size_t redo_cells = 0;
>   double part_of_cube[3][brick::kLevels + 1] = {};  // by reason and level
>   for (const brick::Cell& c : bricks->cells) {
>     if (c.side == brick::kAllRedo) {
>       ++redo_cells;
>       part_of_cube[c.first][c.count] += std::ldexp(1.0, -3 * static_cast<int>(c.count));
>     }
>   }
>   std::printf("  bricks: %zu cells (%zu left to the reference), %.1f MB\n", bricks->cells.size(),
>               redo_cells, bricks->bytes() / 1048576.0);
>   std::printf("    reading the file %.3f s, tables %.3f s, building on %u threads %.3f s\n",
>               reading, filling, threads, took);
>   for (const brick::Reason reason : {brick::kTooLong, brick::kTooCoarse}) {
>     for (int level = 0; level <= brick::kLevels; ++level) {
>       if (part_of_cube[reason][level] > 0.0) {
>         std::printf("    left, %s, level %d: %.4f%% of the cube\n",
>                     reason == brick::kTooLong ? "list too long" : "error too large", level,
>                     100.0 * part_of_cube[reason][level]);
>       }
>     }
>   }
>   std::fflush(stdout);
>   std::string why;
>   double seconds[3] = {};
>   std::unique_ptr<fg::gpu::BrickEngine> card;
>   for (double& s : seconds) {
>     card.reset();
>     card = fg::gpu::BrickEngine::build(*tables, s, why);
>   }
>   if (card == nullptr) {
>     std::printf("  no graphics card: %s\n", why.c_str());
>   } else {
>     fg::brep::Bricks there;
>     const auto same = [](const auto& a, const auto& b) {
>       return a.size() == b.size() && std::memcmp(a.data(), b.data(), a.size() * sizeof(a[0])) == 0;
>     };
>     const bool equal = card->copy(there, why) && same(bricks->grid, there.grid) &&
>                        same(bricks->nodes, there.nodes) && same(bricks->cells, there.cells) &&
>                        same(bricks->words, there.words);
>     std::sort(seconds, seconds + 3);
>     std::printf("    building on the card %.3f s (middle of 3, %.3f to %.3f), %.1fx. %s\n",
>                 seconds[1], seconds[0], seconds[2], took / seconds[1],
>                 equal ? "The same bits" : "DIFFERENT BITS");
>   }
>   if (settings.only_build) {
>     return true;
>   }
>
>   bool good = true;
>   for (const int where : {0, 1, 2}) {
>     if (where == 2 && !settings.near) {
>       break;
>     }
>     const std::size_t n = settings.points;
>     const std::vector<Vec3> made = where == 2 ? near_points(*bricks, info.bounds, n, threads)
>                                               : make_points(info.bounds, n, where == 1);
>     void* in = fg::gpu::pinned(n * sizeof(Vec3));
>     void* back = fg::gpu::pinned(n * sizeof(brick::Answer));
>     std::vector<Vec3> own_in;
>     std::vector<brick::Answer> own_back;
>     if (in == nullptr || back == nullptr) {
>       own_in.resize(n);
>       own_back.resize(n);
>     }
>     const std::span<Vec3> points(own_in.empty() ? static_cast<Vec3*>(in) : own_in.data(), n);
>     const std::span<brick::Answer> from_card(
>         own_back.empty() ? static_cast<brick::Answer*>(back) : own_back.data(), n);
>     std::copy(made.begin(), made.end(), points.begin());
>     std::vector<brick::Answer> from_cpu(n);
>
>     // The reference, on as many points as it takes to be measured well.
>     const std::size_t some = std::min(n, settings.reference / 10);
>     const std::size_t step = n / some;
>     std::vector<double> sink(threads * 64, 0.0);
>     const double ref1 =
>         timed(1, some, [&](std::size_t i) { sink[0] += set->eval(made[i * step]).value.lo(); });
>     const std::size_t many = std::min(n, settings.reference);
>     const double ref_all = timed(threads, many, [&](std::size_t i) {
>       sink[(i % threads) * 64] += set->eval(made[i * (n / many)]).value.lo();
>     });
>
>     const std::size_t part = n / 8;
>     const Clock::time_point t1 = Clock::now();
>     evaluate(*bricks, points.first(part), from_cpu, 1);
>     const double cpu1 = since(t1) / static_cast<double>(part);
>     evaluate(*bricks, points, from_cpu, threads);
>     const Clock::time_point t2 = Clock::now();
>     evaluate(*bricks, points, from_cpu, threads);
>     const double cpu_all = since(t2);
>
>     fg::gpu::BrickTimes times;
>     std::size_t different = 0;
>     if (card != nullptr) {
>       for (int round = 0; round < 3; ++round) {
>         fg::gpu::BrickTimes now;
>         if (!card->evaluate(points, from_card, now, why)) {
>           std::printf("  the graphics card failed: %s\n", why.c_str());
>           return false;
>         }
>         if (round == 0 || now.total < times.total) {
>           times = now;
>         }
>       }
>       for (std::size_t i = 0; i < n; ++i) {
>         different += std::memcmp(&from_cpu[i], &from_card[i], sizeof(brick::Answer)) != 0 ? 1 : 0;
>       }
>     }
>
>     std::vector<std::size_t> redo;
>     std::size_t unknown = 0;
>     std::size_t why_redone[brick::kWhys] = {};
>     double widest = 0.0;
>     for (std::size_t i = 0; i < n; ++i) {
>       if (from_cpu[i].state == brick::kAskReference) {
>         redo.push_back(i);
>         ++why_redone[std::min<std::uint32_t>(from_cpu[i].face, brick::kWhys - 1)];
>       } else if (from_cpu[i].state == brick::kUnknown) {
>         ++unknown;
>       } else {
>         widest = std::max(widest, static_cast<double>(from_cpu[i].bound));
>       }
>     }
>     std::vector<double> kept(redo.size());
>     const double redone = timed(threads, redo.size(), [&](std::size_t i) {
>       kept[i] = set->eval(made[redo[i]]).value.lo();
>     });
>
>     // Against the reference: the pass mark "correct". The reference's own range holds the gaps of
>     // the file: an answer is wrong when it lies farther outside that range than its bound. Answers
>     // that are only right because of the gaps are counted on their own (`gaps`).
>     const std::size_t checked = std::min(n, settings.check);
>     std::vector<double> off(checked, 0.0);
>     std::vector<char> wrong(checked, 0);
>     std::vector<char> gaps(checked, 0);
>     timed(threads, checked, [&](std::size_t k) {
>       const std::size_t i = k * (n / checked);
>       const brick::Answer& a = from_cpu[i];
>       if (a.state == brick::kAskReference) {
>         return;
>       }
>       const FaceSetSample s = set->eval(made[i]);
>       // Beside a face that is not evaluated and is just as near, the distance is known all the
>       // same.
>       const bool knows =
>           (s.lower_ok && s.upper_ok) || (a.state == brick::kCertified &&
>                                          set->unevaluated(made[i]) >= std::fabs(a.value) - a.bound);
>       if (a.state == brick::kUnknown || !knows) {
>         wrong[k] = (a.state == brick::kUnknown) == knows ? 1 : 0;
>         return;
>       }
>       // `s.gaps`: what the range holds of the file's gaps. Of a point that they put on the surface
>       // the reference gives the largest distance only.
>       const bool on = s.sign_by == fg::brep::SignBy::Surface;
>       const double own = on ? 0.0 : std::max(0.0, s.value.rad() - s.gaps);
>       off[k] = on ? std::fabs(std::fabs(a.value) - std::max(0.0, s.value.hi() - s.gaps))
>                   : std::fabs(a.value - s.value.mid());
>       gaps[k] = off[k] > a.bound + own ? 1 : 0;
>       wrong[k] = off[k] > a.bound + own + bricks->slack ? 1 : 0;
>     });
>     const auto wrongs = static_cast<std::size_t>(std::count(wrong.begin(), wrong.end(), 1));
>     const auto by_gaps = static_cast<std::size_t>(std::count(gaps.begin(), gaps.end(), 1)) - wrongs;
>     good = good && wrongs == 0 && different == 0;
>
>     const double count = static_cast<double>(n);
>     const double million = 1e-6;
>     static const char* const kWhere[3] = {"anywhere", "slices", "near the faces"};
>     std::printf("  %s, %.1f million points\n", kWhere[where], count * million);
>     std::printf(
>         "    wrong %zu of %zu checked, right only within the file's gaps %zu, largest "
>         "difference %.2e mm, largest bound %.2e mm, file gaps %.2e mm\n",
>         wrongs, checked, by_gaps, *std::max_element(off.begin(), off.end()), widest, bricks->slack);
>     std::printf("    unknown %.3f%%, back to the reference %.4f%% (%.3f s)\n",
>                 100.0 * unknown / count, 100.0 * redo.size() / count, redone);
>     static const char* const kWhy[brick::kWhys] = {
>         "outside the cube", "the brick has no list", "nothing answers", "a dark face is near",
>         "a box is near",    "a trim cannot be told", "no side",         "not settled together"};
>     for (std::uint32_t r = 0; r < brick::kWhys; ++r) {
>       if (why_redone[r] != 0) {
>         std::printf("      %-22s %.4f%%\n", kWhy[r], 100.0 * why_redone[r] / count);
>       }
>     }
>     // Of the trims that cannot be told, on at most 50,000 of those points: the piece of the
>     // boundary nearest to the foot.
>     std::size_t votes_by[kVoteWhys + 1] = {};
>     std::size_t asked = 0;
>     const brick::View view = bricks->view();
>     for (std::size_t k = 0; k < redo.size() && asked < 50'000; ++k) {
>       if (from_cpu[redo[k]].face == brick::kTrimUnsure) {
>         const int cause = why_unsure(view, made[redo[k]]);
>         ++votes_by[cause < 0 ? kVoteWhys : cause];
>         ++asked;
>       }
>     }
>     static const char* const kVote[kVoteWhys + 1] = {"a box",    "the foot is too uncertain",
>                                                      "a corner", "a link of a chain",
>                                                      "a line",   "an arc",
>                                                      "not found"};
>     for (int r = 0; r <= kVoteWhys && asked != 0; ++r) {
>       if (votes_by[r] != 0) {
>         std::printf("        nearest to the foot: %-26s %5.1f%% of them\n", kVote[r],
>                     100.0 * votes_by[r] / asked);
>       }
>     }
>     // Never more than five: the first wrong points, as they are.
>     int told = 0;
>     for (std::size_t k = 0; k < checked && told < 5; ++k) {
>       if (wrong[k] != 0 || (settings.show_gaps && gaps[k] != 0)) {
>         const std::size_t i = k * (n / checked);
>         const brick::Answer& a = from_cpu[i];
>         const FaceSetSample s = set->eval(made[i]);
>         std::printf(
>             "      WRONG at (%.6f, %.6f, %.6f): bricks state %u value %.6g bound %.3g face "
>             "%u. Reference [%.6g, %.6g] lower %d upper %d sign by %d face %u\n",
>             made[i].x, made[i].y, made[i].z, a.state, a.value, a.bound, a.face, s.value.lo(),
>             s.value.hi(), s.lower_ok ? 1 : 0, s.upper_ok ? 1 : 0, static_cast<int>(s.sign_by),
>             s.face);
>         if (s.has_closest) {
>           const Vec3 x = s.closest.mid();
>           std::printf("        the reference's nearest point: (%.6f, %.6f, %.6f)\n", x.x, x.y, x.z);
>         }
>         if (told == 0) {
>           dump(*bricks, made[i]);
>         }
>         ++told;
>       }
>     }
>     std::printf("    million points a second:\n");
>     std::printf("      reference   1 thread %9.4f   %u threads %9.4f\n", some / ref1 * million,
>                 threads, many / ref_all * million);
>     std::printf("      bricks CPU  1 thread %9.3f   %u threads %9.3f   with redone points %9.3f\n",
>                 million / cpu1, threads, count / cpu_all * million,
>                 count / (cpu_all + redone) * million);
>     if (card != nullptr) {
>       std::printf("      %s  card only %9.3f   with transfers %9.3f   with redone points %9.3f\n",
>                   card->device().c_str(), count / times.kernel * million,
>                   count / times.total * million, count / (times.total + redone) * million);
>       std::printf(
>           "      card against CPU bricks: %.1fx card only, %.1fx with transfers, %.1fx with "
>           "everything. Different bits: %zu\n",
>           cpu_all / times.kernel, cpu_all / times.total,
>           (cpu_all + redone) / (times.total + redone), different);
>       std::printf("      card with everything against the reference: %.1fx\n",
>                   count / (times.total + redone) / (static_cast<double>(many) / ref_all));
>     }
>     fg::gpu::unpin(in);
>     fg::gpu::unpin(back);
>   }
>   return good;
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   Settings settings;
>   bool good = true;
>   for (int i = 1; i < argc; ++i) {
>     const std::string arg = argv[i];
>     const auto number = [&] { return i + 1 < argc ? std::strtoull(argv[++i], nullptr, 10) : 0ULL; };
>     if (arg == "--runs") {
>       settings.runs = number();
>     } else if (arg == "--raster") {
>       settings.raster = std::max<std::size_t>(1, number());
>     } else if (arg == "--points") {
>       settings.points = std::max<std::size_t>(100'000, number());
>     } else if (arg == "--check") {
>       settings.check = std::max<std::size_t>(1, number());
>     } else if (arg == "--entries") {
>       settings.bricks.entries = static_cast<std::uint32_t>(number());
>     } else if (arg == "--only-build") {
>       settings.only_build = true;
>     } else if (arg == "--reference") {
>       settings.reference = std::max<std::size_t>(10, number());
>     } else if (arg == "--threads") {
>       settings.threads = std::max(1U, static_cast<unsigned>(number()));
>     } else if (arg == "--near") {
>       settings.near = true;
>     } else if (arg == "--show-gaps") {
>       settings.show_gaps = true;
>     } else if (arg == "--margin") {
>       settings.bricks.margin = i + 1 < argc ? std::strtod(argv[++i], nullptr) : 0.0;
>     } else if (arg == "--worth") {
>       settings.bricks.worth = i + 1 < argc ? std::strtod(argv[++i], nullptr) : 0.0;
>     } else if (arg == "--deepest") {
>       settings.bricks.deepest = static_cast<int>(number());
>     } else {
>       good = run(arg, settings) && good;
>     }
>     std::fflush(stdout);
>   }
>   return good ? 0 : 1;
> }
> ```
<!-- context:end -->

## Connections
- [[Clock_5]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Runs]] - `contains` [EXTRACTED]
- [[Settings]] - `contains` [EXTRACTED]
- [[VoteWhy]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[dump()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[main()_1]] - `contains` [EXTRACTED]
- [[make_points()]] - `contains` [EXTRACTED]
- [[make_runs()]] - `contains` [EXTRACTED]
- [[near_points()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[run()_1]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[simulate()]] - `contains` [EXTRACTED]
- [[since()_1]] - `contains` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[timed()]] - `contains` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]
- [[why_unsure()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294