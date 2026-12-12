---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 429"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_429
---

# DirectOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::DirectOptions` · in [[direct.h]] · [include/fieldgeom/view/direct.h:85](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:85)

```cpp
struct DirectOptions {
  // How long the piece of a ray may be on which the surface is pinned down, mm. 0: a
  // four-thousandth of the diagonal of the shape's box, as for the triangles.
  double tolerance = 0.0;
  double within_mm = 0.0;  // eval::EvalOptions::within_mm, for an engine with a GPU
  bool spans = true;       // take the entry of a ray from the equations where the design allows
  std::uint32_t most_steps = 2000;  // per ray. Beyond: Hit::Open
  std::optional<CutPlane> cut;      // none: the whole shape
};
```
<!-- context:end -->

## Connections
- [[CutPlane]] - `references` [EXTRACTED]
- [[DirectRequest]] - `references` [EXTRACTED]
- [[cut_5]] - `defines` [EXTRACTED]
- [[direct.h]] - `contains` [EXTRACTED]
- [[direct_view()]] - `references` [EXTRACTED]
- [[most_steps]] - `defines` [EXTRACTED]
- [[optional_5]] - `references` [EXTRACTED]
- [[spans_1]] - `defines` [EXTRACTED]
- [[tolerance_10]] - `defines` [EXTRACTED]
- [[uint32_t_88]] - `references` [EXTRACTED]
- [[within_mm_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_429