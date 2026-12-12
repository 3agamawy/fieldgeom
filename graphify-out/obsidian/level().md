---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# level()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:56)

```cpp
// A move across the axis (m.z is exactly 0): the distance of a stage never falls when the point
// moves away from the axis at one height, so the least over the move is the distance at the least
// distance from the axis. That one is the distance from a point to a segment, in closed form.
bool level(const IVec3& q, const IVec3& m, Interval& r, double& at) {
  at = 0.0;
  if (zero(m.x) && zero(m.y)) {
    r = sqrt(sqr(q.x) + sqr(q.y));
    return true;
  }
  const Interval len = sqrt(sqr(m.x) + sqr(m.y));
  if (!(len.lo() > 0.0)) {
    return false;
  }
  const Interval along = (q.x * m.x + q.y * m.y) / len;
  const Interval across = (q.x * m.y - q.y * m.x) / len;
  const Interval past = max(Interval(0.0), max(-along, along - len));
  r = sqrt(sqr(across) + sqr(past));
  at = std::clamp(along.mid() / len.mid(), 0.0, 1.0);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-eval()_10]] - `calls` [EXTRACTED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-range()_9]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sweep.cpp]] - `contains` [EXTRACTED]
- [[zero()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4