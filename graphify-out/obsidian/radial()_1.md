---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# radial()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:171](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:171)

```cpp
FG_HD Radial radial(const float* v, V3 p, bool direct) {  // v: a z R c
  const V3 z = v3(v + 3);
  const float up = dot(z, p);
  Radial o = finish_radial(v3(v), p - up * z, v[6], v[7], direct);
  o.up = up;
  return o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[dot()_4]] - `calls` [EXTRACTED]
- [[finish_radial()]] - `calls` [EXTRACTED]
- [[foot_of()]] - `calls` [EXTRACTED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[v3()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86