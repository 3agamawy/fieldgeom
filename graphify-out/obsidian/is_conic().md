---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 41"
location: "L74"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_41
---

# is_conic()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:74](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:74)

```cpp
// A curve whose frame and numbers say where it runs: the three above, hyperbola and parabola.
constexpr bool is_conic(CurveKind k) noexcept {
  return k <= CurveKind::Ellipse || k == CurveKind::Hyperbola || k == CurveKind::Parabola;
}
```
<!-- context:end -->

## Connections
- [[dot-curve()_2]] - `calls` [INFERRED]
- [[dot-middle_of()]] - `calls` [INFERRED]
- [[dot-surface()_4]] - `calls` [INFERRED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[has_data()]] - `calls` [INFERRED]
- [[is_exact()_1]] - `calls` [INFERRED]
- [[point_on()]] - `calls` [INFERRED]
- [[pointers_of()]] - `calls` [INFERRED]
- [[steps_along()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_41