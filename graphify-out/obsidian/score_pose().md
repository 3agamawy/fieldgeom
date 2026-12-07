---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 86"
location: "L70"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_86
---

# score_pose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:70)

```cpp
FG_HD PoseScore score_pose(const View& view, const Ball* body, std::uint32_t balls,
                           const Pose& pose) {
  PoseScore o;
  const double w = static_cast<double>(pose.turn[0]);
  const double x = static_cast<double>(pose.turn[1]);
  const double y = static_cast<double>(pose.turn[2]);
  const double z = static_cast<double>(pose.turn[3]);
  const double s = 2.0 / (w * w + x * x + y * y + z * z);
  const double turn[9] = {
      1.0 - s * (y * y + z * z), s * (x * y - w * z),       s * (x * z + w * y),
      s * (x * y + w * z),       1.0 - s * (x * x + z * z), s * (y * z - w * x),
      s * (x * z - w * y),       s * (y * z + w * x),       1.0 - s * (x * x + y * y)};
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
    double p[3] = {pose.x + (turn[0] * b[0] + turn[1] * b[1] + turn[2] * b[2]),
                   pose.y + (turn[3] * b[0] + turn[4] * b[1] + turn[5] * b[2]),
                   pose.z + (turn[6] * b[0] + turn[7] * b[1] + turn[8] * b[2])};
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
    const Answer a = lookup(view, p[0], p[1], p[2]);
    const float noise = 2.4e-7F * (size(a.value) + ball.radius);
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
      }
    } else {
      room = side_of(view, p[0], p[1], p[2], a) > 0.0F ? a.value : -kFar;
      const float least = room > 0.0F ? (room - ball.radius) - noise : -kFar;
      float& into = a.state == kUnknown ? o.vague : o.open;
      into = smaller(into, least);
    }
  }
  o.known.at_least = smaller(o.known.at_least, o.vague);
  return o;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[View]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[larger()]] - `calls` [INFERRED]
- [[lookup()]] - `calls` [INFERRED]
- [[score()_1]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]
- [[side_of()_1]] - `calls` [INFERRED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_86