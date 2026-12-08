---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 223"
location: "L86"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_223
---

# score_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:86)

```cpp
// Puts what the pose says about one solid into `o`. kFine: with the second look of brick_fine.h.
template <bool kFine>
FG_HD void score_solid(const Placed& solid, std::uint32_t number, const Ball* body,
                       std::uint32_t balls, const double* place, const double* turn, PoseScore& o) {
  const View& view = solid.view;
  const double low[3] = {view.x, view.y, view.z};
  const double side = static_cast<double>(1U << kLevels) / view.scale;
  // The distance changes by no more than the way between two points. So from the ball asked last,
  // whose centre has nothing nearer than `room`, others are seen to have more clearance than the
  // least one so far, and are not asked.
  float room = -kFar;
  V3 from_ball{0.0F, 0.0F, 0.0F};
  for (std::uint32_t i = 0; i < balls; ++i) {
    const Ball& ball = body[i];
    const V3 centre{ball.x, ball.y, ball.z};
    const float way = norm(centre - from_ball) + ball.radius;
    if (room - 1.00001F * way > o.known.clearance) {
      continue;
    }
    from_ball = centre;
    room = -kFar;
    const double b[3] = {static_cast<double>(ball.x), static_cast<double>(ball.y),
                         static_cast<double>(ball.z)};
    double p[3] = {place[0] + (turn[0] * b[0] + turn[1] * b[1] + turn[2] * b[2]),
                   place[1] + (turn[3] * b[0] + turn[4] * b[1] + turn[5] * b[2]),
                   place[2] + (turn[6] * b[0] + turn[7] * b[1] + turn[8] * b[2])};
    // Outside the cube, with c the nearest point in it: everything in the cube is seen from c at a
    // right angle or more, so the distance is at least the root of |p - c|^2 + d(c)^2.
    double beyond = 0.0;
    for (int k = 0; k < 3; ++k) {
      const double lo = low[k] + 1e-9 * side;
      const double hi = low[k] + (1.0 - 1e-9) * side;
      const double in = p[k] < lo ? lo : (p[k] > hi ? hi : p[k]);
      beyond += (p[k] - in) * (p[k] - in);
      p[k] = in;
    }
    Answer a = lookup(view, p[0], p[1], p[2]);
    // Only where it could be the nearest ball.
    if constexpr (kFine) {
      if (may_look_again(view, a) &&
          (beyond > 0.0 || a.value - ball.radius - solid.more < o.known.clearance)) {
        a = second_look(view, p[0], p[1], p[2]);
      }
    }
    const float noise = 2.4e-7F * (size(a.value) + ball.radius) + solid.more;
    if (beyond > 0.0) {
      const float from = a.state == kCertified ? larger(a.value - a.bound, 0.0F) : a.value;
      const float far = (1.0F - 4.8e-7F) * root(static_cast<float>(beyond) + from * from);
      o.vague = smaller(o.vague, (far - ball.radius) - noise);
      room = far;
    } else if (a.state == kCertified) {
      const float clearance = (a.value - ball.radius) + 0.0F;  // never -0
      room = a.value - a.bound;
      const float bound = a.bound + noise;
      o.known.at_least = smaller(o.known.at_least, clearance - bound);
      if (clearance < o.known.clearance) {
        o.known.clearance = clearance;
        o.known.bound = bound;
        o.known.ball = i;
        o.known.face = a.face;
        o.known.gx = a.gx;
        o.known.gy = a.gy;
        o.known.gz = a.gz;
        o.known.solid = number;
        turn_out(solid, o.known.gx, o.known.gy, o.known.gz);
      }
    } else {
      room = side_of(view, p[0], p[1], p[2], a) > 0.0F ? a.value : -kFar;
      const float least = room > 0.0F ? (room - ball.radius) - noise : -kFar;
      float& into = a.state == kUnknown ? o.vague : o.open;
      into = smaller(into, least);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[FG_HD_3]] - `references` [EXTRACTED]
- [[Placed_6]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[larger()]] - `calls` [INFERRED]
- [[may_look_again()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[root()_1]] - `calls` [INFERRED]
- [[score_pose()]] - `calls` [EXTRACTED]
- [[second_look()]] - `calls` [INFERRED]
- [[side_of()_1]] - `calls` [INFERRED]
- [[size()]] - `calls` [INFERRED]
- [[smaller()]] - `calls` [INFERRED]
- [[turn_out()]] - `calls` [INFERRED]
- [[uint32_t_41]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_223