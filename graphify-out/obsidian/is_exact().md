---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 94"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_94
---

# is_exact()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:70)

```cpp
constexpr bool is_exact(SurfaceKind k) noexcept { return k <= SurfaceKind::Torus; }
```
<!-- context:end -->

## Connections
- [[CurveKind]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_94