---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 265"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_265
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
- [[Params_3]] - `references` [EXTRACTED]
- [[Shape_14]] - `references` [EXTRACTED]
- [[at()_1]] - `references` [EXTRACTED]
- [[cases()]] - `references` [EXTRACTED]
- [[inside()_3]] - `references` [EXTRACTED]
- [[k_5]] - `defines` [EXTRACTED]
- [[label()]] - `references` [EXTRACTED]
- [[patches()]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[query_points()]] - `references` [EXTRACTED]
- [[sample_surface()]] - `references` [EXTRACTED]
- [[shape_13]] - `defines` [EXTRACTED]
- [[size_7]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_265