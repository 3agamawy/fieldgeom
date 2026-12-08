---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# outline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:216](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:216)

```cpp
// How far q is outside the outline of a plate, seen from above.
FG_HOT float outline(const float* k, V q) {
  const float a = abs_of(q.x) - k[0];
  const float b = abs_of(q.y) - k[1];
  return (a > 0.0F && b > 0.0F ? length(a, b) : max_of(a, b)) - k[3];
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[beside()_1]] - `calls` [EXTRACTED]
- [[distance()]] - `calls` [EXTRACTED]
- [[foot()_2]] - `calls` [EXTRACTED]
- [[foot_on()]] - `calls` [INFERRED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214