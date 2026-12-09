---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 345"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# bricks_score.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/bricks_score.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp) · 208 lines

Recent commits:

- 2026-12-09 · `4d1b40515` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (208 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include <algorithm>
> #include <atomic>
> #include <cmath>
> #include <thread>
>
> #include "fieldgeom/brep/brick_score.h"
>
> namespace fg::brep {
>
> using brick::Ball;
> using brick::kFar;
> using brick::Open;
> using brick::Pose;
> using brick::Poses;
> using brick::Score;
>
> namespace {
>
> // work(part) on so many threads.
> template <class F>
> void on_threads(unsigned parts, const F& work) {
>   std::vector<std::thread> pool;
>   for (unsigned part = 1; part < parts; ++part) {
>     pool.emplace_back(work, part);
>   }
>   work(0U);
>   for (std::thread& t : pool) {
>     t.join();
>   }
> }
>
> // What the reference says about a pose. Where it cannot tell either, the floor still holds.
> Score ask(std::span<const Stand> solids, std::span<const Ball> body, const Pose& pose,
>           const Open& open, float tolerance) {
>   Score o;
>   const double w = pose.turn[0];
>   const Vec3 v{pose.turn[1], pose.turn[2], pose.turn[3]};
>   const double s = 2.0 / (w * w + dot(v, v));
>   bool lost = false;
>   for (std::uint32_t i = 0; i < body.size(); ++i) {
>     const Vec3 b{body[i].x, body[i].y, body[i].z};
>     const Vec3 at = Vec3{pose.x, pose.y, pose.z} + b + s * cross(v, w * b + cross(v, b));
>     for (std::uint32_t k = 0; k < solids.size(); ++k) {
>       const double slack = solids[k].set->info().tolerance;
>       // With the gaps of the whole solid, which the scores state (docs/specs/P2.md, section 14).
>       const FaceSetSample a =
>           solids[k].set->eval(to_local(solids[k].at, at), {true, false, true, false});
>       if (!a.lower_ok || !a.upper_ok) {
>         lost = true;
>         continue;
>       }
>       const double clearance = a.value.mid() - static_cast<double>(body[i].radius);
>       const double own = a.sign_by == SignBy::Surface || a.sign_by == SignBy::None
>                              ? a.value.rad()
>                              : std::max(0.0, a.value.rad() - slack);
>       const double noise = 2.4e-7 * (std::fabs(a.value.mid()) + body[i].radius);
>       const auto bound = static_cast<float>(own + noise);
>       const float value = static_cast<float>(clearance) + 0.0F;
>       o.at_least = std::min(o.at_least, value - bound);
>       if (value < o.clearance) {
>         o.clearance = value;
>         o.bound = bound;
>         o.pose = open.pose;
>         o.ball = i;
>         o.face = a.face;
>         o.solid = k;
>         const Frame3& f = solids[k].at;
>         const Vec3 g = a.gradient.x * f.x + a.gradient.y * f.y + a.gradient.z * f.z;
>         o.gx = static_cast<float>(g.x);
>         o.gy = static_cast<float>(g.y);
>         o.gz = static_cast<float>(g.z);
>       }
>     }
>   }
>   if (lost) {
>     o.at_least = std::min(o.at_least, open.floor);
>   }
>   // Only the change: the pose itself is counted already.
>   const bool gouging = open.gouging != 0U || o.clearance < -tolerance;
>   const bool unsure = !gouging && (open.unsure != 0U || (lost && open.floor < -tolerance));
>   o.gouging = (gouging ? 1U : 0U) - open.gouging;
>   o.unsure = (unsure ? 1U : 0U) - open.unsure;
>   return o;
> }
>
> }  // namespace
>
> std::string check_poses(std::span<const Ball> body, const Poses& poses, std::size_t runs,
>                         std::size_t designs) {
>   if (body.empty()) {
>     return "the body has no balls";
>   }
>   if (poses.size() >= brick::kNoPose || runs >= brick::kNoPose) {
>     return "too many poses for one call";
>   }
>   for (std::size_t i = 0; i < body.size(); ++i) {
>     const Ball& b = body[i];
>     if (!std::isfinite(b.x + b.y + b.z + b.radius) || b.radius < 0.0F) {
>       return "ball " + std::to_string(i) + " is not a ball";
>     }
>   }
>   // One version stands for all: the others have the same places.
>   if (poses.versions != 1 &&
>       (poses.runs == 0 || runs != std::size_t{poses.versions} * poses.runs)) {
>     return "the runs are not those of the versions";
>   }
>   const std::size_t own = poses.versions == 1 ? runs : poses.runs;
>   for (std::size_t i = 0; i < poses.count && !poses.looked_over; ++i) {
>     const Pose& p = poses.at[i];
>     const float length = p.turn[0] * p.turn[0] + p.turn[1] * p.turn[1] + p.turn[2] * p.turn[2] +
>                          p.turn[3] * p.turn[3];
>     if (p.run >= own || !std::isfinite(p.x + p.y + p.z) || !(length > 1e-6F && length < 1e6F)) {
>       return "pose " + std::to_string(i) +
>              (p.run >= own ? " names a run that is not there" : " is not a place and a turn");
>     }
>     if (designs != 0 && std::size_t{p.design} + (poses.versions - 1) >= designs) {
>       return "pose " + std::to_string(i) + " names a design that is not there";
>     }
>   }
>   return {};
> }
>
> void score(const Bricks& bricks, std::span<const Ball> body, const Poses& poses, float tolerance,
>            std::span<Score> runs, std::vector<Open>& open, unsigned threads) {
>   const brick::Placed alone = brick::placed(bricks.view());
>   score(std::span(&alone, 1), body, poses, tolerance, runs, open, threads);
> }
>
> void score(std::span<const brick::Placed> solids, std::span<const Ball> body, const Poses& poses,
>            float tolerance, std::span<Score> runs, std::vector<Open>& open, unsigned threads,
>            std::span<const prim::formula::View> designs, const brick::Go& go) {
>   const auto count = static_cast<std::uint32_t>(solids.size());
>   const auto balls = static_cast<std::uint32_t>(body.size());
>   const float reach = brick::reach_of(body);
>   struct Part {
>     std::vector<Score> runs;
>     std::vector<Open> open;
>   };
>   std::vector<Part> parts(std::max(1U, threads));
>   std::atomic<std::size_t> next{0};
>   std::atomic<bool> stopped{false};
>   on_threads(static_cast<unsigned>(parts.size()), [&](unsigned number) {
>     constexpr std::size_t kShare = 256;
>     Part& part = parts[number];
>     part.runs.resize(runs.size());
>     for (std::size_t at = next.fetch_add(kShare); at < poses.size(); at = next.fetch_add(kShare)) {
>       if (number == 0 && go && !go(static_cast<double>(at) / static_cast<double>(poses.size()))) {
>         stopped = true;
>       }
>       if (stopped) {
>         break;
>       }
>       for (std::size_t i = at; i < std::min(poses.size(), at + kShare); ++i) {
>         const Pose pose = poses[i];
>         const auto index = static_cast<std::uint32_t>(i);
>         const brick::PoseScore o =
>             full_score(solids.data(), count, designs.empty() ? nullptr : designs.data(),
>                        body.data(), balls, reach, pose);
>         const bool listed = is_open(o);
>         const Score s = add_pose(o, index, tolerance, listed);
>         if (listed) {
>           part.open.push_back({index, o.open, s.gouging, s.unsure});
>         }
>         merge(part.runs[pose.run], s);
>       }
>     }
>   });
>   for (const Part& part : parts) {
>     for (std::size_t i = 0; i < runs.size(); ++i) {
>       merge(runs[i], part.runs[i]);
>     }
>     open.insert(open.end(), part.open.begin(), part.open.end());
>   }
> }
>
> std::size_t settle(const FaceSet& set, std::span<const Ball> body, const Poses& poses,
>                    float tolerance, std::span<Score> runs, std::span<const Open> open,
>                    unsigned threads) {
>   const Stand alone{&set, Frame3{}};
>   return settle(std::span(&alone, 1), body, poses, tolerance, runs, open, threads);
> }
>
> std::size_t settle(std::span<const Stand> solids, std::span<const Ball> body, const Poses& poses,
>                    float tolerance, std::span<Score> runs, std::span<const Open> open,
>                    unsigned threads) {
>   std::vector<Open> ask_for;
>   for (const Open& o : open) {
>     if (o.floor < std::max(runs[poses[o.pose].run].clearance, -tolerance)) {
>       ask_for.push_back(o);
>     }
>   }
>   std::vector<Score> got(ask_for.size());
>   std::atomic<std::size_t> next{0};
>   const auto parts =
>       static_cast<unsigned>(std::min<std::size_t>(std::max(1U, threads), 1 + ask_for.size() / 8));
>   on_threads(parts, [&](unsigned) {
>     for (std::size_t i = next++; i < ask_for.size(); i = next++) {
>       got[i] = ask(solids, body, poses[ask_for[i].pose], ask_for[i], tolerance);
>     }
>   });
>   for (std::size_t i = 0; i < ask_for.size(); ++i) {
>     merge(runs[poses[ask_for[i].pose].run], got[i]);
>   }
>   return ask_for.size();
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[algorithm]] - `imports` [EXTRACTED]
- [[ask()_3]] - `contains` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[check_poses()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[on_threads()]] - `contains` [EXTRACTED]
- [[score()]] - `contains` [EXTRACTED]
- [[settle()_1]] - `contains` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345