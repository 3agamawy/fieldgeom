---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 141"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:69)

```cpp
inline Interval norm(const IVec3& a) { return sqrt(sqr_norm(a)); }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[direction()]] - `calls` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[sqr_norm()]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_141