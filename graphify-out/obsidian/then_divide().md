---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 251"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# then_divide()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:149](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:149)

```cpp
// The map "first a, then divide by s" (s > 0).
inline IAffine then_divide(const IAffine& a, double s) {
  IAffine r;
  const Interval d(s);
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      r.m[i][j] = a.m[i][j] / d;
    }
  }
  r.c = {a.c.x / d, a.c.y / d, a.c.z / d};
  return r;
}
```
<!-- context:end -->

## Connections
- [[dot-lower()]] - `calls` [INFERRED]
- [[IAffine]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251