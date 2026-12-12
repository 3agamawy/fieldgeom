---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:85)

```cpp
  Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    Interval r;
    double at = 0.0;
    if (zero(m.z) && level(q, m, r, at)) {
      return stage_distance(stage, r, q.z);
    }
    // Below: the stage at every place of the move at once. Above: the stage at three places,
    // each of which is a place the tool does take.
    const double lo = along_move(stage, q, m, Interval(0.0, 1.0)).lo();
    double hi = kInf;
    for (const double t : {0.0, 0.5, 1.0}) {
      hi = std::min(hi, along_move(stage, q, m, Interval(t)).hi());
    }
    return {lo, hi};
  }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[LinearMoveSweep]] - `method` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[along_move()]] - `calls` [EXTRACTED]
- [[level()]] - `calls` [EXTRACTED]
- [[stage_distance()]] - `calls` [INFERRED]
- [[zero()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4