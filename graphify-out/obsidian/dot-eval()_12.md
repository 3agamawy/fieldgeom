---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::eval` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:93](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:93)

```cpp
  // A move whose box is certainly farther than the best answer so far is not asked. That changes
  // no bit of the answer: the lower end of every move is never below what its box says.
  SweptSample eval(const Vec3& p) const { return sample(p, cull_); }
```
<!-- context:end -->

## Connections
- [[dot-sample()]] - `calls` [EXTRACTED]
- [[Swept]] - `method` [EXTRACTED]
- [[SweptSample]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14