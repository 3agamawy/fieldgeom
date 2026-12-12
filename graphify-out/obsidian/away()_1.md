---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# away()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:33)

```cpp
// A distance that every point of `p` certainly keeps from the box. 0 when they may touch.
double away(const Box3& b, const IVec3& p) {
  const Interval at[3] = {p.x, p.y, p.z};
  const double lo[3] = {b.lo.x, b.lo.y, b.lo.z};
  const double hi[3] = {b.hi.x, b.hi.y, b.hi.z};
  Interval sum(0.0);
  for (int i = 0; i < 3; ++i) {
    const double gap =
        std::max({0.0, (Interval(lo[i]) - at[i]).lo(), (at[i] - Interval(hi[i])).lo()});
    sum = sum + sqr(Interval(gap));
  }
  return std::max(0.0, sqrt(sum).lo());
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Sweptasked()]] - `calls` [EXTRACTED]
- [[Sweptplain()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40