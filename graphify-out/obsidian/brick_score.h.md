---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# brick_score.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_score.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h) · 518 lines

Recent commits:

- 2026-12-10 · `83dcecce9` · bricks: solids without freeform faces do not pay for them on the GPU
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Scores of simulated motions (docs/reports/STEP5.md, stage 2). A body, such as a tool with its
// holder, is a set of balls. A run is one simulated motion: poses that the body takes one after the
// other. The score of a run says how close the body comes to the solid, where, and how often it
// cuts into it. Processor and graphics card run the same code and give the same bits, in whatever
// order and on however many cards the poses are done.
//
// The balls are the body: a ball-nosed tip is exact, a cylinder is only as good as its cover.
//
// What the body is held against can be several solids, each in its place, such as a part and the
// fixture that holds it (brick_scene.h). It can also be a design by its formula (prim/formula.h),
// beside them: every pose says which one, so many versions of a design are tried in one call.
```

> [!abstract]- Full source (518 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Scores of simulated motions (docs/reports/STEP5.md, stage 2). A body, such as a tool with its
> // holder, is a set of balls. A run is one simulated motion: poses that the body takes one after the
> // other. The score of a run says how close the body comes to the solid, where, and how often it
> // cuts into it. Processor and graphics card run the same code and give the same bits, in whatever
> // order and on however many cards the poses are done.
> //
> // The balls are the body: a ball-nosed tip is exact, a cylinder is only as good as its cover.
> //
> // What the body is held against can be several solids, each in its place, such as a part and the
> // fixture that holds it (brick_scene.h). It can also be a design by its formula (prim/formula.h),
> // beside them: every pose says which one, so many versions of a design are tried in one call.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <functional>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/brick_kernel.h"
> #include "fieldgeom/brep/brick_scene.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/prim/formula.h"
>
> #ifdef __CUDACC__
> #define FG_HD_MEMBER __host__ __device__
> #else
> #define FG_HD_MEMBER
> #endif
>
> namespace fg::brep {
>
> namespace brick {
>
> struct Ball {
>   float x, y, z;  // in the body's own frame
>   float radius;
> };
>
> struct Pose {
>   double x, y, z;  // where the origin of the body is
>   float turn[4];   // how it is turned: a quaternion w x y z of any length but zero
>   std::uint32_t run;
>   std::uint32_t design;  // which one of the designs. Without designs it means nothing
> };
>
> inline constexpr std::uint32_t kNoPose = 0xFFFFFFFFU;
>
> // Poses to score. `versions`: all of them once for each of so many designs, without a copy of them.
> // Pose i is then at[i % count] with i / count more as its design, and that many times `runs` more
> // as its run.
> struct Poses {
>   const Pose* at = nullptr;
>   std::size_t count = 0;
>   std::uint32_t versions = 1;
>   std::uint32_t runs = 0;  // of one version
>   // check_poses() has passed these poses once. It need not look at each of them again.
>   bool looked_over = false;
>
>   Poses() = default;
>   Poses(std::span<const Pose> all) : at(all.data()), count(all.size()) {}
>   Poses(const std::vector<Pose>& all) : at(all.data()), count(all.size()) {}
>   Poses(std::span<const Pose> all, std::uint32_t designs, std::uint32_t runs_each)
>       : at(all.data()), count(all.size()), versions(designs), runs(runs_each) {}
>   FG_HD_MEMBER std::size_t size() const { return count * versions; }
>   FG_HD_MEMBER Pose operator[](std::size_t i) const {
>     if (versions == 1) {
>       return at[i];
>     }
>     const auto all = static_cast<std::uint32_t>(count);
>     const std::uint32_t version = static_cast<std::uint32_t>(i) / all;
>     Pose p = at[static_cast<std::uint32_t>(i) % all];
>     p.run += version * runs;
>     p.design += version;
>     return p;
>   }
> };
>
> // Called now and then with the share that is done. False: stop, the scores are not wanted any more.
> using Go = std::function<bool(double)>;
>
> // The clearance of a ball is the distance of its centre less its radius: negative when it cuts in.
> // The true least clearance is between at_least and clearance + bound. The gaps of the file come on
> // top. at_least is lower than clearance - bound where a face that is not evaluated is near, or
> // where balls are outside the cube of the bricks (BrickOptions::margin).
> struct Score {
>   float clearance = kFar;  // the least that is known. kFar: none is
>   float bound = 0.0F;
>   float at_least = kFar;
>   std::uint32_t pose = kNoPose;  // where it is: which pose, which ball, which face
>   std::uint32_t ball = 0;
>   std::uint32_t face = 0;
>   std::uint32_t solid = 0;                // and of which solid. Their count: of the design
>   float gx = 0.0F, gy = 0.0F, gz = 0.0F;  // the way out from there
>   std::uint32_t gouging = 0;              // poses with a clearance below -tolerance
>   std::uint32_t unsure = 0;               // poses that may be, which nobody can tell
> };
>
> // A pose with a ball that only the reference can answer and that may be the nearest one.
> struct Open {
>   std::uint32_t pose;
>   float floor;            // no such ball of the pose has less clearance
>   std::uint32_t gouging;  // how the pose is counted so far, as in Score
>   std::uint32_t unsure;
> };
>
> // What one pose says.
> struct PoseScore {
>   Score known;         // at_least: of the balls that are not left to the reference
>   float open = kFar;   // of those that are
>   float vague = kFar;  // the part of at_least that comes from balls without an answer
> };
>
> // How far the balls reach from the origin of the body, at most.
> inline float reach_of(std::span<const Ball> body) {
>   float most = 0.0F;
>   for (const Ball& b : body) {
>     most = larger(most, norm(V3{b.x, b.y, b.z}) + b.radius);
>   }
>   return 1.00001F * most;
> }
>
> // Puts what the pose says about one solid into `o`. kFine: with the second look of brick_fine.h.
> template <bool kFine, bool kPatches = true>
> FG_HD void score_solid(const Placed& solid, std::uint32_t number, const Ball* body,
>                        std::uint32_t balls, const double* place, const double* turn, PoseScore& o) {
>   const View& view = solid.view;
>   const double low[3] = {view.x, view.y, view.z};
>   const double side = static_cast<double>(1U << kLevels) / view.scale;
>   // The distance changes by no more than the way between two points. So from the ball asked last,
>   // whose centre has nothing nearer than `room`, others are seen to have more clearance than the
>   // least one so far, and are not asked.
>   float room = -kFar;
>   V3 from_ball{0.0F, 0.0F, 0.0F};
>   for (std::uint32_t i = 0; i < balls; ++i) {
>     const Ball& ball = body[i];
>     const V3 centre{ball.x, ball.y, ball.z};
>     const float way = norm(centre - from_ball) + ball.radius;
>     if (room - 1.00001F * way > o.known.clearance) {
>       continue;
>     }
>     from_ball = centre;
>     room = -kFar;
>     const double b[3] = {static_cast<double>(ball.x), static_cast<double>(ball.y),
>                          static_cast<double>(ball.z)};
>     double p[3] = {place[0] + (turn[0] * b[0] + turn[1] * b[1] + turn[2] * b[2]),
>                    place[1] + (turn[3] * b[0] + turn[4] * b[1] + turn[5] * b[2]),
>                    place[2] + (turn[6] * b[0] + turn[7] * b[1] + turn[8] * b[2])};
>     // Outside the cube, with c the nearest point in it: everything in the cube is seen from c at a
>     // right angle or more, so the distance is at least the root of |p - c|^2 + d(c)^2.
>     double beyond = 0.0;
>     for (int k = 0; k < 3; ++k) {
>       const double lo = low[k] + 1e-9 * side;
>       const double hi = low[k] + (1.0 - 1e-9) * side;
>       const double in = p[k] < lo ? lo : (p[k] > hi ? hi : p[k]);
>       beyond += (p[k] - in) * (p[k] - in);
>       p[k] = in;
>     }
>     Answer a = lookup<kPatches>(view, p[0], p[1], p[2]);
>     // Only where it could be the nearest ball.
>     if constexpr (kFine) {
>       if (may_look_again(view, a) &&
>           (beyond > 0.0 || a.value - ball.radius - solid.more < o.known.clearance)) {
>         a = second_look<kPatches>(view, p[0], p[1], p[2]);
>       }
>     }
>     const float noise = 2.4e-7F * (size(a.value) + ball.radius) + solid.more;
>     if (beyond > 0.0) {
>       const float from = a.state == kCertified ? larger(a.value - a.bound, 0.0F) : a.value;
>       const float far = (1.0F - 4.8e-7F) * root(static_cast<float>(beyond) + from * from);
>       o.vague = smaller(o.vague, (far - ball.radius) - noise);
>       room = far;
>     } else if (a.state == kCertified) {
>       const float clearance = (a.value - ball.radius) + 0.0F;  // never -0
>       room = a.value - a.bound;
>       const float bound = a.bound + noise;
>       o.known.at_least = smaller(o.known.at_least, clearance - bound);
>       if (clearance < o.known.clearance) {
>         o.known.clearance = clearance;
>         o.known.bound = bound;
>         o.known.ball = i;
>         o.known.face = a.face;
>         o.known.gx = a.gx;
>         o.known.gy = a.gy;
>         o.known.gz = a.gz;
>         o.known.solid = number;
>         turn_out(solid, o.known.gx, o.known.gy, o.known.gz);
>       }
>     } else {
>       room = side_of<kPatches>(view, p[0], p[1], p[2], a) > 0.0F ? a.value : -kFar;
>       const float least = room > 0.0F ? (room - ball.radius) - noise : -kFar;
>       float& into = a.state == kUnknown ? o.vague : o.open;
>       into = smaller(into, least);
>     }
>   }
> }
>
> FG_HD bool is_open(const PoseScore& o) { return o.open < o.known.clearance; }
>
> // What a first run leaves over of a pose in a design. The GPU does many poses in step, and they
> // would all wait for the few that need a closer look. So those are done by themselves.
> struct Later {
>   static constexpr std::uint32_t kMost = 6;
>   float floor = kFar;       // none of the balls that need a closer look has less clearance
>   float rest = kFar;        // nor has any other ball that was not asked about
>   std::uint32_t count = 0;  // of those that need it. More than kMost: the pose is done anew
>   std::uint32_t ball[kMost] = {};
>   float least[kMost] = {};  // their clearance is no less
>
>   FG_HD_MEMBER void add(std::uint32_t i, float clearance) {
>     floor = smaller(floor, clearance);
>     for (std::uint32_t k = 0; k < kMost; ++k) {  // no index that the GPU would need memory for
>       if (k == count) {
>         ball[k] = i;
>         least[k] = clearance;
>       }
>     }
>     ++count;
>   }
> };
> FG_HD bool needs_look(const PoseScore& o, const Later& l) { return l.floor < o.known.clearance; }
> // Nearer by less than this does not count. A shank along a wall touches it with every ball, and one
> // of them will do.
> inline constexpr float kNoNearer = 1.0e-4F;
>
> // The same for a design. Score::face is then 32 * step + face of its formula.
> struct DesignScorer {
>   const prim::formula::View& design;
>   std::uint32_t number;
>   const Ball* body;
>   const double* place;
>   const double* turn;
>   PoseScore& o;
>
>   FG_HD_MEMBER prim::formula::Point centre(std::uint32_t i) const {
>     const double b[3] = {static_cast<double>(body[i].x), static_cast<double>(body[i].y),
>                          static_cast<double>(body[i].z)};
>     return prim::formula::point(design,
>                                 place[0] + (turn[0] * b[0] + turn[1] * b[1] + turn[2] * b[2]),
>                                 place[1] + (turn[3] * b[0] + turn[4] * b[1] + turn[5] * b[2]),
>                                 place[2] + (turn[6] * b[0] + turn[7] * b[1] + turn[8] * b[2]));
>   }
>   // No less than this is the clearance of a ball of which run() says `s`.
>   FG_HD_MEMBER float least(const prim::formula::Slot& s, float radius) const {
>     const float lo = prim::formula::at_least(s);
>     return lo > -kFar ? (lo - radius) - 4.8e-7F * (size(lo) + radius) : -kFar;
>   }
>   // Everything that can be said about ball i. Where that needs a closer look than kQuick, the least
>   // clearance that it can have, or else kFar.
>   template <prim::formula::Look kLook>
>   FG_HD_MEMBER float ask(std::uint32_t i) const {
>     namespace f = prim::formula;
>     const f::Point p = centre(i);
>     const f::Answer a = f::evaluate<kLook>(design, p);
>     const float radius = body[i].radius;
>     const bool exact = a.state == f::kExact;
>     if (a.hi < kFar) {
>       const float at = exact ? 0.5F * (a.hi + a.lo) : a.hi;
>       const float clearance = (at - radius) + 0.0F;
>       if (clearance < o.known.clearance) {
>         o.known.clearance = clearance;
>         o.known.bound = (exact ? 0.5F * (a.hi - a.lo) : 0.0F) + 4.8e-7F * (size(at) + radius);
>         o.known.ball = i;
>         o.known.face = 32U * a.step + a.face;
>         o.known.gx = a.gx;
>         o.known.gy = a.gy;
>         o.known.gz = a.gz;
>         o.known.solid = number;
>       }
>     }
>     const float least = a.lo > -kFar ? (a.lo - radius) - 4.8e-7F * (size(a.lo) + radius) : -kFar;
>     if constexpr (kLook == f::kQuick) {
>       if (!exact) {
>         return least;
>       }
>     }
>     float& into = exact ? o.known.at_least : o.vague;
>     into = smaller(into, least);
>     return kFar;
>   }
> };
> // The centres of the balls in float32, for the quick looks: float64 is slow on most GPUs. `off`:
> // how far off one can be.
> struct QuickPlace {
>   float at[3];
>   float turn[9];
>
>   FG_HD_MEMBER prim::formula::Point centre(const Ball& b, float& off) const {
>     const prim::formula::V p{at[0] + (turn[0] * b.x + turn[1] * b.y + turn[2] * b.z),
>                              at[1] + (turn[3] * b.x + turn[4] * b.y + turn[5] * b.z),
>                              at[2] + (turn[6] * b.x + turn[7] * b.y + turn[8] * b.z)};
>     off = 5.0e-7F * (size(b.x) + size(b.y) + size(b.z)) +
>           1.3e-7F * (size(p.x) + size(p.y) + size(p.z));
>     return {p, {0.0F, 0.0F, 0.0F}};
>   }
> };
> // A quick look at all balls first, and then everything about those that can be the nearest. With
> // kQuick the ones that need a closer look go into `later`, and nothing is known yet of how near
> // they are. Then balls that have kGuess more clearance than such a one has at least are left out:
> // most of the time they are farther off.
> template <prim::formula::Look kLook>
> FG_HD void score_design(const DesignScorer& s, std::uint32_t balls, Later& later) {
>   constexpr std::uint32_t kSome = 32;
>   constexpr float kGuess = 1.0F;
>   const auto ask = [&](std::uint32_t i) {
>     const float least = s.ask<kLook>(i);
>     if (least < kFar) {
>       later.add(i, least);
>     }
>   };
>   // Who has more clearance than this does not matter.
>   const auto bar = [&] { return smaller(s.o.known.clearance, later.floor + kGuess); };
>   ask(0);
>   QuickPlace quick;
>   for (int i = 0; i < 3; ++i) {
>     quick.at[i] = static_cast<float>(s.place[i] - s.design.centre[i]);
>   }
>   for (int i = 0; i < 9; ++i) {
>     quick.turn[i] = static_cast<float>(s.turn[i]);
>   }
>   for (std::uint32_t from = 0; from < balls; from += kSome) {
>     float least[kSome];
>     float room = -kFar;
>     V3 from_ball{0.0F, 0.0F, 0.0F};
>     const std::uint32_t count = balls - from < kSome ? balls - from : kSome;
>     for (std::uint32_t k = 0; k < count; ++k) {
>       const Ball& ball = s.body[from + k];
>       const V3 centre{ball.x, ball.y, ball.z};
>       least[k] = kFar;
>       if (from + k == 0) {
>         continue;
>       }
>       const float seen = room - 1.00001F * (norm(centre - from_ball) + ball.radius);
>       if (seen > bar()) {
>         later.rest = smaller(later.rest, seen);
>         continue;
>       }
>       float off = 0.0F;
>       const prim::formula::Point p = quick.centre(ball, off);
>       const prim::formula::Slot slot = prim::formula::run(s.design, p);
>       from_ball = centre;
>       room = prim::formula::at_least(slot) - off;
>       least[k] = s.least(slot, ball.radius) - off;
>     }
>     while (true) {
>       std::uint32_t next = 0;
>       for (std::uint32_t k = 1; k < count; ++k) {
>         next = least[k] < least[next] ? k : next;
>       }
>       if (least[next] >= kFar || least[next] > bar() - kNoNearer) {
>         later.rest = smaller(later.rest, least[next]);
>         break;
>       }
>       least[next] = kFar;
>       ask(from + next);
>     }
>   }
> }
>
> FG_HD void turn_of(const Pose& pose, double* turn) {
>   const double w = static_cast<double>(pose.turn[0]);
>   const double x = static_cast<double>(pose.turn[1]);
>   const double y = static_cast<double>(pose.turn[2]);
>   const double z = static_cast<double>(pose.turn[3]);
>   const double s = 2.0 / (w * w + x * x + y * y + z * z);
>   turn[0] = 1.0 - s * (y * y + z * z);
>   turn[1] = s * (x * y - w * z);
>   turn[2] = s * (x * z + w * y);
>   turn[3] = s * (x * y + w * z);
>   turn[4] = 1.0 - s * (x * x + z * z);
>   turn[5] = s * (y * z - w * x);
>   turn[6] = s * (x * z - w * y);
>   turn[7] = s * (y * z + w * x);
>   turn[8] = 1.0 - s * (x * x + y * y);
> }
>
> // The closer looks that score_pose<false> left over. False: one of the balls that it did not ask
> // about may be nearer after all, so the pose has to be done anew, with score_pose<true>.
> template <prim::formula::Look kLook = prim::formula::kAll>
> FG_HD bool look_closer(const prim::formula::View& design, const Ball* body, const Pose& pose,
>                        const Later& later, std::uint32_t solids, PoseScore& o) {
>   double turn[9];
>   turn_of(pose, turn);
>   const double place[3] = {pose.x, pose.y, pose.z};
>   const DesignScorer s{design, solids, body, place, turn, o};
>   float rest = later.rest;
>   for (std::uint32_t k = 0; k < later.count && k < Later::kMost; ++k) {
>     if (later.least[k] > o.known.clearance - kNoNearer) {
>       rest = smaller(rest, later.least[k]);
>     } else {
>       s.ask<kLook>(later.ball[k]);
>     }
>   }
>   o.known.at_least = smaller(o.known.at_least, smaller(o.vague, rest));
>   return rest > o.known.clearance - kNoNearer;
> }
>
> // `reach`: reach_of(body). `designs` can be null. Without kFine it leaves things over: `later`, and
> // what is_open() says.
> template <bool kFine, bool kPatches = true>
> FG_HD PoseScore score_pose(const Placed* solids, std::uint32_t count,
>                            const prim::formula::View* designs, const Ball* body,
>                            std::uint32_t balls, float reach, const Pose& pose, Later& later) {
>   double turn[9];
>   turn_of(pose, turn);
>   PoseScore o;
>   for (std::uint32_t i = 0; i < count; ++i) {
>     const Placed solid = solids[i];  // a copy: the card keeps it at hand
>     double place[3];
>     brick::into(solid, pose.x, pose.y, pose.z, place);
>     // A solid that is farther off than the nearest thing so far is not asked.
>     if (count > 1 && from_box(solid, place) - reach > o.known.clearance) {
>       continue;
>     }
>     if (solid.still != 0) {
>       score_solid<kFine, kPatches>(solid, i, body, balls, place, turn, o);
>       continue;
>     }
>     double turned[9];
>     for (int r = 0; r < 3; ++r) {
>       for (int c = 0; c < 3; ++c) {
>         turned[3 * r + c] = solid.turn[3 * r] * turn[c] + solid.turn[3 * r + 1] * turn[3 + c] +
>                             solid.turn[3 * r + 2] * turn[6 + c];
>       }
>     }
>     score_solid<kFine, kPatches>(solid, i, body, balls, place, turned, o);
>   }
>   if (designs != nullptr) {
>     const prim::formula::View design = designs[pose.design];
>     const double place[3] = {pose.x, pose.y, pose.z};
>     score_design<kFine ? prim::formula::kAll : prim::formula::kQuick>(
>         DesignScorer{design, count, body, place, turn, o}, balls, later);
>     if (needs_look(o, later)) {
>       return o;
>     }
>     o.known.at_least = smaller(o.known.at_least, later.rest);
>   }
>   o.known.at_least = smaller(o.known.at_least, o.vague);
>   return o;
> }
>
> // Puts b into a. The order does not matter: the least clearance wins, then the first pose.
> FG_HD bool nearer(const Score& a, const Score& b) {
>   return a.clearance < b.clearance || (a.clearance == b.clearance && a.pose < b.pose);
> }
> FG_HD void merge(Score& a, const Score& b) {
>   const float at_least = smaller(a.at_least, b.at_least);
>   const std::uint32_t gouging = a.gouging + b.gouging;
>   const std::uint32_t unsure = a.unsure + b.unsure;
>   a = nearer(b, a) ? b : a;
>   a.at_least = at_least;
>   a.gouging = gouging;
>   a.unsure = unsure;
> }
>
> // First the quick run, then the closer looks at the design, and all of it where that left the pose
> // open.
> inline PoseScore full_score(const Placed* solids, std::uint32_t count,
>                             const prim::formula::View* designs, const Ball* body,
>                             std::uint32_t balls, float reach, const Pose& pose) {
>   Later later;
>   PoseScore o = score_pose<false>(solids, count, designs, body, balls, reach, pose, later);
>   if (!is_open(o) &&
>       (!needs_look(o, later) || (later.count <= Later::kMost &&
>                                  look_closer(designs[pose.design], body, pose, later, count, o)))) {
>     return o;
>   }
>   Later none;
>   return score_pose<true>(solids, count, designs, body, balls, reach, pose, none);
> }
> // Turns what a pose says into what it adds to its run. `listed`: it is on the open list.
> FG_HD Score add_pose(const PoseScore& o, std::uint32_t pose, float tolerance, bool listed) {
>   Score s = o.known;
>   s.pose = s.clearance < kFar ? pose : kNoPose;
>   s.gouging = s.clearance < -tolerance ? 1 : 0;
>   const float rest = listed ? o.vague : smaller(o.vague, o.open);
>   s.at_least = smaller(s.at_least, rest);
>   s.unsure = s.gouging == 0 && rest < -tolerance ? 1 : 0;
>   return s;
> }
>
> }  // namespace brick
>
> // Puts every pose into runs[pose.run], on the processor. What only the reference can answer goes on
> // the list `open`. Every pose must be finite and name a run (check_poses).
> // The same poses may name designs (Pose::design) when there are any.
> void score(std::span<const brick::Placed> solids, std::span<const brick::Ball> body,
>            const brick::Poses& poses, float tolerance, std::span<brick::Score> runs,
>            std::vector<brick::Open>& open, unsigned threads,
>            std::span<const prim::formula::View> designs = {}, const brick::Go& go = {});
> void score(const Bricks& bricks, std::span<const brick::Ball> body, const brick::Poses& poses,
>            float tolerance, std::span<brick::Score> runs, std::vector<brick::Open>& open,
>            unsigned threads);
>
> // Empty when the poses and the body can be scored. Else it says what is wrong.
> // `designs`: how many there are.
> std::string check_poses(std::span<const brick::Ball> body, const brick::Poses& poses,
>                         std::size_t runs, std::size_t designs = 0);
>
> // A solid in its place, for the reference: `at` is its own frame in the world.
> struct Stand {
>   const FaceSet* set = nullptr;
>   Frame3 at;
> };
>
> // Asks the reference about the open poses that can change a score, and puts the answers in.
> // Returns how many it asked.
> std::size_t settle(std::span<const Stand> solids, std::span<const brick::Ball> body,
>                    const brick::Poses& poses, float tolerance, std::span<brick::Score> runs,
>                    std::span<const brick::Open> open, unsigned threads);
> std::size_t settle(const FaceSet& set, std::span<const brick::Ball> body, const brick::Poses& poses,
>                    float tolerance, std::span<brick::Score> runs, std::span<const brick::Open> open,
>                    unsigned threads);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Ball]] - `contains` [EXTRACTED]
- [[Formula_16]] - `imports` [EXTRACTED]
- [[Go]] - `contains` [EXTRACTED]
- [[Later]] - `contains` [EXTRACTED]
- [[Open]] - `contains` [EXTRACTED]
- [[Pose]] - `contains` [EXTRACTED]
- [[PoseScore]] - `contains` [EXTRACTED]
- [[QuickPlace]] - `contains` [EXTRACTED]
- [[Score]] - `contains` [EXTRACTED]
- [[Stand]] - `contains` [EXTRACTED]
- [[add_pose()]] - `contains` [EXTRACTED]
- [[apisimulate.h]] - `imports` [EXTRACTED]
- [[ask()_1]] - `contains` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[brick_engine.cu]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[brick_scene.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[bricks_score.cpp]] - `imports` [EXTRACTED]
- [[bricks_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[design_speed.cpp]] - `imports` [EXTRACTED]
- [[full_score()]] - `contains` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[is_open()]] - `contains` [EXTRACTED]
- [[least()_1]] - `contains` [EXTRACTED]
- [[look_closer()]] - `contains` [EXTRACTED]
- [[merge()]] - `contains` [EXTRACTED]
- [[nearer()]] - `contains` [EXTRACTED]
- [[needs_look()]] - `contains` [EXTRACTED]
- [[operator()]] - `contains` [EXTRACTED]
- [[reach_of()]] - `contains` [EXTRACTED]
- [[score_design()]] - `contains` [EXTRACTED]
- [[score_pose()]] - `contains` [EXTRACTED]
- [[score_solid()]] - `contains` [EXTRACTED]
- [[span_34]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[turn_of()]] - `contains` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111