---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 251"
location: "L138"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_251
---

# then()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:138](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:138)

```cpp
// The map "first a, then b".
inline IAffine then(const IAffine& a, const IAffine& b) {
  IAffine r;
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      r.m[i][j] = b.m[i][0] * a.m[0][j] + b.m[i][1] * a.m[1][j] + b.m[i][2] * a.m[2][j];
    }
  }
  r.c = b.linear(a.c) + b.c;
  return r;
}
```
<!-- context:end -->

## Connections
- [[dot-linear()_2]] - `calls` [INFERRED]
- [[dot-lower()]] - `calls` [INFERRED]
- [[Framesbetween()]] - `calls` [INFERRED]
- [[IAffine]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_251