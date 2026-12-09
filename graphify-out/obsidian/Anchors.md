---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 120"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# Anchors

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Anchors` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:132](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:132)

```cpp
// A point of the solid, or of a boundary, near some place.
template <class R>
struct Anchors {
  static constexpr int kMost = 4;
  P<R> x[kMost];
  R far[kMost];
  R err[kMost];
  int count;

  FG_HD void offer(R distance, const P<R>& point, R error, R same) {
    for (int i = 0; i < count; ++i) {
      const P<R> d = x[i] - point;
      if (dot(d, d) < same * same) {
        return;
      }
    }
    if (count == kMost) {
      if (!(distance < far[kMost - 1])) {
        return;
      }
      --count;
    }
    int i = count++;
    for (; i > 0 && far[i - 1] > distance; --i) {
      x[i] = x[i - 1];
      far[i] = far[i - 1];
      err[i] = err[i - 1];
    }
    x[i] = point;
    far[i] = distance;
    err[i] = error;
  }
  FG_HD void offer(const Anchors& o, R same) {
    for (int i = 0; i < o.count; ++i) {
      offer(o.far[i], o.x[i], o.err[i], same);
    }
  }
};
```
<!-- context:end -->

## Connections
- [[dot-measure()]] - `references` [EXTRACTED]
- [[dot-offer()_1]] - `method` [EXTRACTED]
- [[Batch]] - `references` [EXTRACTED]
- [[CellSum]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[VoteSum]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[count_1]] - `defines` [EXTRACTED]
- [[err_1]] - `defines` [EXTRACTED]
- [[far_1]] - `defines` [EXTRACTED]
- [[kMost_1]] - `defines` [EXTRACTED]
- [[x_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120