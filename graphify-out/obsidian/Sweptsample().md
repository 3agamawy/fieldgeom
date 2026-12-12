---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 28"
location: "L346"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# Swept::sample()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::sample` · in [[sweep.cpp]] · [src/sweep/sweep.cpp:346](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:346)

```cpp
SweptSample Swept::sample(const Vec3& p, bool cull) const {
  const Plain f = plain(IVec3(p), cull, false);
  SweptSample out;
  out.value = f.value;
  out.move = f.move;
  out.stage = f.stage;
  const Move& mv = moves_[f.move];
  const Vec3 q = p - mv.from - f.at * (mv.to - mv.from);
  const double r = hypot2(q.x, q.y);
  const Slope s = stage_slope(tool_.stages[f.stage], r, q.z);
  const Vec3 n = r > 0.0 ? Vec3{s.r * q.x / r, s.r * q.y / r, s.z} : Vec3{s.r, 0.0, s.z};
  out.gradient = n;
  out.upper_ok = true;
  out.lower_ok = f.value.lo() > 0.0;
  if (out.lower_ok) {
    return out;  // outside: the least distance is the distance
  }
  // Inside, or on the surface. The value says how deep the point is in the tool at one place.
  // The swept solid may be deeper. It is not when a point of its surface is that near: one
  // point certainly inside and one certainly outside, a nudge apart, have such a point between
  // them.
  const double step = kNudge + 8.0 * (f.value.hi() - f.value.lo());
  if (!std::isfinite(step)) {
    return out;
  }
  const Vec3 on = p - f.value.mid() * n;
  const Vec3 in = on - step * n;
  const Vec3 beyond = on + step * n;
  if (plain(IVec3(in), cull, false).value.hi() < 0.0 &&
      plain(IVec3(beyond), cull, false).value.lo() > 0.0) {
    out.has_closest = true;
    out.closest = hull(IVec3(in), IVec3(beyond));
    const double reach =
        std::max(norm(IVec3(p) - IVec3(in)).hi(), norm(IVec3(p) - IVec3(beyond)).hi());
    out.value = Interval(-reach, std::max(-reach, f.value.hi()));
    out.lower_ok = true;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Swept]] - `method` [EXTRACTED]
- [[SweptSample]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[stage_slope()]] - `calls` [INFERRED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28