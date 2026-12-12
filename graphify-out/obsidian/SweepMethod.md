---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 40"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# SweepMethod

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::SweepMethod` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:45)

```cpp
// How the least over one move is found. Behind an interface, so that another way can take its
// place (the method for curved moves comes with C3).
class SweepMethod {
 public:
  virtual ~SweepMethod() = default;
  // `q` is the point as seen from the start of the move (the point minus Move::from) and `m` the
  // move (to minus from). Encloses the least, over t in [0, 1], of stage_distance at q - t m.
  virtual Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
  // The same for a box of points: encloses the least of every one of them.
  virtual Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
  // What the field of one stage over one move promises.
  virtual DistanceClass distance_class() const = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-distance_class()]] - `method` [EXTRACTED]
- [[dot-eval()_4]] - `method` [EXTRACTED]
- [[dot-range()_3]] - `method` [EXTRACTED]
- [[dot-~SweepMethod()]] - `method` [EXTRACTED]
- [[C1. The cusp, and the tests that belong to sweeps]] - `references` [INFERRED]
- [[LinearMoveSweep]] - `inherits` [EXTRACTED]
- [[linear_move_sweep()]] - `references` [EXTRACTED]
- [[sweep.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40