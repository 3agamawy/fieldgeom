---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Surface and Curve Kinds"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# is_exact()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[model.h]] · [include/fieldgeom/brep/model.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:59)

```cpp
constexpr bool is_exact(SurfaceKind k) noexcept { return k <= SurfaceKind::Torus; }
```
<!-- context:end -->

## Connections
- [[CurveKind]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `calls` [INFERRED]
- [[model.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds