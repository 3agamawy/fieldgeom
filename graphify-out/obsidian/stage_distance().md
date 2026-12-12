---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 4"
location: "L67"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_4
---

# stage_distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:67)

```cpp
Interval stage_distance(const Stage& s, const Interval& r, const Interval& z) {
  const Interval zero(0.0);
  // At or below the top: the stage is a strip without end upward, rounded at its lower corners,
  // cut off by the plane of the top. Every term grows with qx and qy, so the enclosure of the
  // strip is the exact range of it.
  const auto below = [&](const Interval& at) {
    const Interval qx = r - (s.radius - s.corner);
    const Interval qy = (s.bottom + s.corner) - at;
    const Interval strip =
        sqrt(sqr(max(qx, zero)) + sqr(max(qy, zero))) + min(max(qx, qy), zero) - s.corner;
    return max(strip, at - s.top);
  };
  // Above the top: the nearest point is on the top face or on its rim.
  const auto above = [&](const Interval& at) {
    return sqrt(sqr(max(r - s.radius, zero)) + sqr(max(at - s.top, zero)));
  };
  if (z.hi() <= s.top.lo()) {
    return below(z);
  }
  if (z.lo() >= s.top.hi()) {
    return above(z);
  }
  const Interval lower(z.lo(), std::min(z.hi(), s.top.hi()));
  const Interval upper(std::max(z.lo(), s.top.lo()), z.hi());
  return hull(below(lower), above(upper));
}
```
<!-- context:end -->

## Connections
- [[dot-eval()_10]] - `calls` [INFERRED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-range()_9]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[along_move()]] - `calls` [INFERRED]
- [[profile.cpp]] - `contains` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_4