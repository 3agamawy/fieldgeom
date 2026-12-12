---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:76)

```cpp
  Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    Interval r;
    double at = 0.0;
    if (zero(m.z) && level(q, m, r, at)) {
      return {stage_distance(stage, r, q.z), at};
    }
    return sampled(stage, q, m);
  }
```
<!-- context:end -->

## Connections
- [[dot-sampled()]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Least]] - `references` [EXTRACTED]
- [[LinearMoveSweep]] - `method` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[level()]] - `calls` [EXTRACTED]
- [[stage_distance()]] - `calls` [INFERRED]
- [[zero()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4