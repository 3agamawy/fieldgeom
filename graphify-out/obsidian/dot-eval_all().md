---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# .eval_all()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::eval_all` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:96](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:96)

```cpp
  // The same with every move asked. For the tests that compare the two.
  SweptSample eval_all(const Vec3& p) const { return sample(p, false); }
```
<!-- context:end -->

## Connections
- [[dot-sample()]] - `calls` [EXTRACTED]
- [[Swept]] - `method` [EXTRACTED]
- [[SweptSample]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14