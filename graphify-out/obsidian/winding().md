---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 237"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_237
---

# winding()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:247](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:247)

```cpp
// How many times the face's loops go around the point, in the chart. Not 0: inside.
inline int winding(const brep::Surface& s, const LoopPoints& loops, Vec3 q) {
  double qu = 0;
  double qv = 0;
  chart(s, q, qu, qv);
  double total = 0.0;
  for (const std::vector<Vec3>& pts : loops) {
    for (std::size_t i = 0; i < pts.size(); ++i) {
      double au = 0;
      double av = 0;
      double bu = 0;
      double bv = 0;
      chart(s, pts[i], au, av);
      chart(s, pts[(i + 1) % pts.size()], bu, bv);
      au -= qu;
      av -= qv;
      bu -= qu;
      bv -= qv;
      total += std::atan2(au * bv - av * bu, au * bu + av * bv);
    }
  }
  return static_cast<int>(std::lround(total / (2 * kPi)));
}
```
<!-- context:end -->

## Connections
- [[Face_16]] - `references` [EXTRACTED]
- [[LoopPoints]] - `references` [EXTRACTED]
- [[Model_20]] - `references` [EXTRACTED]
- [[Surface_14]] - `references` [EXTRACTED]
- [[TEST()_29]] - `calls` [INFERRED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[chart()]] - `calls` [EXTRACTED]
- [[face_cloud()]] - `calls` [EXTRACTED]
- [[face_loops()]] - `calls` [EXTRACTED]
- [[winding()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_237