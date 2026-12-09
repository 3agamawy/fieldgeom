---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L1032"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:1032](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:1032)

```cpp
template <Look kLook = kAll>
FG_HOT Answer evaluate(const View& v, const Point& p) {
  return finish<kLook>(v, p, run(v, p));
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163