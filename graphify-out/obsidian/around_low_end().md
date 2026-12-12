---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 147"
location: "L223"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_147
---

# around_low_end()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:223](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:223)

```cpp
// How far q is outside of the sides and the low end. `o`: outline().
FG_HOT float around_low_end(const Step& l, float o, V q) {
  const float u = o + l.round;
  const float below = beyond(l, -q.z, l.k[2], 0U);
  const float w = below + l.round;
  return u > 0.0F && w > 0.0F ? length(u, w) - l.round : max_of(o, below);
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[beside()]] - `calls` [EXTRACTED]
- [[beyond()_1]] - `calls` [EXTRACTED]
- [[distance()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_147