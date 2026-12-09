---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# exact_sum()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:159](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:159)

```cpp
// a + b without rounding: the sum and what it leaves.
FG_HOT float exact_sum(float a, float b, float& rest) {
  const float s = a + b;
  const float bb = s - a;
  rest = (a - (s - bb)) + (b - bb);
  return s;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[moved()_1]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163