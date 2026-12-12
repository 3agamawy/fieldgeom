---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 251"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# .apply()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IAffine::apply` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:121](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:121)

```cpp
  IVec3 apply(const IVec3& p) const { return linear(p) + c; }
```
<!-- context:end -->

## Connections
- [[dot-linear()_2]] - `calls` [EXTRACTED]
- [[Framesmove()]] - `calls` [INFERRED]
- [[IAffine]] - `method` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[sample_leaf()]] - `calls` [INFERRED]
- [[to_own()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_251