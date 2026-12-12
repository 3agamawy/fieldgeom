---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# along_move()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:47)

```cpp
// The distance of the stage at q - t m.
Interval along_move(const Stage& s, const IVec3& q, const IVec3& m, const Interval& t) {
  const Interval x = q.x - t * m.x;
  const Interval y = q.y - t * m.y;
  return stage_distance(s, sqrt(sqr(x) + sqr(y)), q.z - t * m.z);
}
```
<!-- context:end -->

## Connections
- [[dot-add()_5]] - `calls` [EXTRACTED]
- [[dot-range()_9]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[stage_distance()]] - `calls` [INFERRED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4