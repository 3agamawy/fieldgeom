---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 147"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_147
---

# within()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:205](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:205)

```cpp
// And x where it is between them, or else the end that it is beyond.
FG_HOT float within(const Step& l, float x, float k, std::uint32_t low, std::uint32_t high) {
  return beyond(l, x, k, high) > 0.0F ? k : (beyond(l, -x, k, low) > 0.0F ? -k : x);
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[beyond()_1]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_147