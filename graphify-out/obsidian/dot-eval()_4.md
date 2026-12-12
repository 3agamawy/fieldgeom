---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 40"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::SweepMethod::eval` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:50)

```cpp
  // `q` is the point as seen from the start of the move (the point minus Move::from) and `m` the
  // move (to minus from). Encloses the least, over t in [0, 1], of stage_distance at q - t m.
  virtual Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
```
<!-- context:end -->

## Connections
- [[SweepMethod]] - `method` [EXTRACTED]
- [[Sweptplain()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_40