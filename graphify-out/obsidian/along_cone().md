---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L210"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# along_cone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:210](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:210)

```cpp
// Where on the side of a cone, 0 at the low end and 1 at the high one. An open end goes on.
FG_HOT float along_cone(const Step& l, float t) {
  t = t < 0.0F && (l.open & 2U) == 0U ? 0.0F : t;
  return t > 1.0F && (l.open & 4U) == 0U ? 1.0F : t;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[distance()]] - `calls` [EXTRACTED]
- [[foot()_2]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163