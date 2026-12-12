---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 40"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::SweepMethod::range` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:52)

```cpp
  // The same for a box of points: encloses the least of every one of them.
  virtual Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const = 0;
```
<!-- context:end -->

## Connections
- [[SweepMethod]] - `method` [EXTRACTED]
- [[Sweptplain()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_40