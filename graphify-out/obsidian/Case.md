---
source_file: "tests/prim_support.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# Case

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Case` · in [[prim_support.h]] · [tests/prim_support.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:29)

```cpp
struct Case {
  Shape shape;
  Params k;
  double size;  // roughly how far the surface reaches from the origin
};
```
<!-- context:end -->

## Connections
- [[Params_2]] - `references` [EXTRACTED]
- [[Shape_12]] - `references` [EXTRACTED]
- [[at()_2]] - `references` [EXTRACTED]
- [[cases()]] - `references` [EXTRACTED]
- [[inside()]] - `references` [EXTRACTED]
- [[k_1]] - `defines` [EXTRACTED]
- [[label()]] - `references` [EXTRACTED]
- [[patches()]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[query_points()]] - `references` [EXTRACTED]
- [[sample_surface()]] - `references` [EXTRACTED]
- [[shape_11]] - `defines` [EXTRACTED]
- [[size_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers