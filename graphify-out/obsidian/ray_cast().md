---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 322"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# ray_cast()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.cpp]] · [src/query/query.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp:30)

```cpp
RayHit ray_cast(const compile::Program& program, const Vec3& origin, const Vec3& way,
                double t_max) {
  RayHit out;
  const double length = norm(way);
  if (!(length > 0.0) || !std::isfinite(length) || !(t_max >= 0.0)) {
    out.certain = false;
    return out;
  }
  const Vec3 dir = way / length;
  const auto at = [&](double t) { return eval::evaluate(program, origin + t * dir).distance; };
  const auto finish = [&](double t) {
    out.hit = true;
    out.t = t;
    out.point = origin + t * dir;
    const eval::Detail d = eval::evaluate(program, out.point);
    out.sample = d.sample;
    out.within = std::max(std::abs(d.distance.lo()), std::abs(d.distance.hi()));
    return out;
  };
  constexpr double kNear = 2e-6;
  constexpr std::uint32_t kMostSteps = 10'000;
  double t = 0.0;
  for (; out.steps < kMostSteps && t <= t_max; ++out.steps) {
    const Interval d = at(t);
    if (d.hi() < 0.0) {
      out.started_inside = t == 0.0;
      return finish(t);
    }
    if (d.lo() > kNear) {
      t += d.lo();
      continue;
    }
    if (!std::isfinite(d.lo()) || !std::isfinite(d.hi())) {
      out.certain = false;
      out.t = t;
      out.point = origin + t * dir;
      return out;
    }
    // Next to the surface. Go on in small steps until the ray is inside, or away from it again.
    const double stride = std::max(1e-5, 0.25 * (d.hi() - d.lo()));
    if (stride > 1e-3) out.certain = false;  // hardly anything is known here
    double step = 1e-7;
    double before = t;
    bool away = false;
    for (int k = 0; k < 400 && !away; ++k) {
      const double next = before + step;
      const Interval there = at(next);
      if (there.hi() < 0.0) {
        double lo = before;
        double hi = next;
        while (hi - lo > 1e-9 * (1.0 + hi)) {
          const double mid = 0.5 * (lo + hi);
          (at(mid).hi() < 0.0 ? hi : lo) = mid;
        }
        return finish(0.5 * (lo + hi));
      }
      away = there.lo() > 2.0 * kNear;
      before = next;
      step = std::min(2.0 * step, stride);
    }
    if (!away) return finish(t);  // it runs along the surface
    t = before;
  }
  if (t <= t_max) {
    // Out of steps: it runs along the surface, close by, or nothing is certain here.
    if (at(t).hi() < 0.05) return finish(t);
    out.certain = false;
  }
  out.t = std::min(t, t_max);
  out.point = origin + out.t * dir;
  return out;
}
```
<!-- context:end -->

## Connections
- [[8. Three ways to form the surface, side by side]] - `references` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Marks 101 and 102 the three paths on the same parts]] - `references` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[RayHit]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[query.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322