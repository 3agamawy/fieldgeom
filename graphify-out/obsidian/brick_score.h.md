---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 87"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_87
---

# brick_score.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_score.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h) · 191 lines

Recent commits:

- 2026-12-07 · `c74b6f08` · gpu: scores of simulated motions, worked out on one or several cards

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
```

> [!abstract]- Full source (191 lines)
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
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/brick_kernel.h"
> #include "fieldgeom/brep/bricks.h"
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
>   std::uint32_t unused;
> };
>
> inline constexpr std::uint32_t kNoPose = 0xFFFFFFFFU;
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
> FG_HD PoseScore score_pose(const View& view, const Ball* body, std::uint32_t balls,
>                            const Pose& pose) {
>   PoseScore o;
>   const double w = static_cast<double>(pose.turn[0]);
>   const double x = static_cast<double>(pose.turn[1]);
>   const double y = static_cast<double>(pose.turn[2]);
>   const double z = static_cast<double>(pose.turn[3]);
>   const double s = 2.0 / (w * w + x * x + y * y + z * z);
>   const double turn[9] = {
>       1.0 - s * (y * y + z * z), s * (x * y - w * z),       s * (x * z + w * y),
>       s * (x * y + w * z),       1.0 - s * (x * x + z * z), s * (y * z - w * x),
>       s * (x * z - w * y),       s * (y * z + w * x),       1.0 - s * (x * x + y * y)};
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
>     double p[3] = {pose.x + (turn[0] * b[0] + turn[1] * b[1] + turn[2] * b[2]),
>                    pose.y + (turn[3] * b[0] + turn[4] * b[1] + turn[5] * b[2]),
>                    pose.z + (turn[6] * b[0] + turn[7] * b[1] + turn[8] * b[2])};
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
>     const Answer a = lookup(view, p[0], p[1], p[2]);
>     const float noise = 2.4e-7F * (size(a.value) + ball.radius);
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
>       }
>     } else {
>       room = side_of(view, p[0], p[1], p[2], a) > 0.0F ? a.value : -kFar;
>       const float least = room > 0.0F ? (room - ball.radius) - noise : -kFar;
>       float& into = a.state == kUnknown ? o.vague : o.open;
>       into = smaller(into, least);
>     }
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
> // Turns what a pose says into what it adds to its run. True: it belongs on the open list. `listed`
> // says that there is room on it.
> FG_HD bool is_open(const PoseScore& o) { return o.open < o.known.clearance; }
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
> void score(const Bricks& bricks, std::span<const brick::Ball> body,
>            std::span<const brick::Pose> poses, float tolerance, std::span<brick::Score> runs,
>            std::vector<brick::Open>& open, unsigned threads);
>
> // Empty when the poses and the body can be scored. Else it says what is wrong.
> std::string check_poses(std::span<const brick::Ball> body, std::span<const brick::Pose> poses,
>                         std::size_t runs);
>
> // Asks the reference about the open poses that can change a score, and puts the answers in.
> // Returns how many it asked.
> std::size_t settle(const FaceSet& set, std::span<const brick::Ball> body,
>                    std::span<const brick::Pose> poses, float tolerance,
>                    std::span<brick::Score> runs, std::span<const brick::Open> open,
>                    unsigned threads);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Ball]] - `contains` [EXTRACTED]
- [[Open]] - `contains` [EXTRACTED]
- [[Pose]] - `contains` [EXTRACTED]
- [[PoseScore]] - `contains` [EXTRACTED]
- [[Score]] - `contains` [EXTRACTED]
- [[add_pose()]] - `contains` [EXTRACTED]
- [[brick_engine.cu]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[bricks_score.cpp]] - `imports` [EXTRACTED]
- [[bricks_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[is_open()]] - `contains` [EXTRACTED]
- [[merge()]] - `contains` [EXTRACTED]
- [[nearer()]] - `contains` [EXTRACTED]
- [[score_pose()]] - `contains` [EXTRACTED]
- [[span_21]] - `imports` [EXTRACTED]
- [[string_76]] - `imports` [EXTRACTED]
- [[vector_81]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_87