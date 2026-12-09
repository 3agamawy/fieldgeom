---
source_file: "src/brep/bricks_score.cpp"
type: "code"
community: "Community 29"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_score.cpp]] · [src/brep/bricks_score.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_score.cpp:34)

```cpp
// What the reference says about a pose. Where it cannot tell either, the floor still holds.
Score ask(std::span<const Stand> solids, std::span<const Ball> body, const Pose& pose,
          const Open& open, float tolerance) {
  Score o;
  const double w = pose.turn[0];
  const Vec3 v{pose.turn[1], pose.turn[2], pose.turn[3]};
  const double s = 2.0 / (w * w + dot(v, v));
  bool lost = false;
  for (std::uint32_t i = 0; i < body.size(); ++i) {
    const Vec3 b{body[i].x, body[i].y, body[i].z};
    const Vec3 at = Vec3{pose.x, pose.y, pose.z} + b + s * cross(v, w * b + cross(v, b));
    for (std::uint32_t k = 0; k < solids.size(); ++k) {
      const double slack = solids[k].set->info().tolerance;
      // With the gaps of the whole solid, which the scores state (docs/specs/P2.md, section 14).
      const FaceSetSample a =
          solids[k].set->eval(to_local(solids[k].at, at), {true, false, true, false});
      if (!a.lower_ok || !a.upper_ok) {
        lost = true;
        continue;
      }
      const double clearance = a.value.mid() - static_cast<double>(body[i].radius);
      const double own = a.sign_by == SignBy::Surface || a.sign_by == SignBy::None
                             ? a.value.rad()
                             : std::max(0.0, a.value.rad() - slack);
      const double noise = 2.4e-7 * (std::fabs(a.value.mid()) + body[i].radius);
      const auto bound = static_cast<float>(own + noise);
      const float value = static_cast<float>(clearance) + 0.0F;
      o.at_least = std::min(o.at_least, value - bound);
      if (value < o.clearance) {
        o.clearance = value;
        o.bound = bound;
        o.pose = open.pose;
        o.ball = i;
        o.face = a.face;
        o.solid = k;
        const Frame3& f = solids[k].at;
        const Vec3 g = a.gradient.x * f.x + a.gradient.y * f.y + a.gradient.z * f.z;
        o.gx = static_cast<float>(g.x);
        o.gy = static_cast<float>(g.y);
        o.gz = static_cast<float>(g.z);
      }
    }
  }
  if (lost) {
    o.at_least = std::min(o.at_least, open.floor);
  }
  // Only the change: the pose itself is counted already.
  const bool gouging = open.gouging != 0U || o.clearance < -tolerance;
  const bool unsure = !gouging && (open.unsure != 0U || (lost && open.floor < -tolerance));
  o.gouging = (gouging ? 1U : 0U) - open.gouging;
  o.unsure = (unsure ? 1U : 0U) - open.unsure;
  return o;
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[Ball]] - `references` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[Stand]] - `references` [EXTRACTED]
- [[bricks_score.cpp]] - `contains` [EXTRACTED]
- [[settle()_1]] - `calls` [EXTRACTED]
- [[span_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29