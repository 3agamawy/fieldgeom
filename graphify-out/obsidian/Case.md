---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 81"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_81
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
- [[Shape_29]] - `references` [EXTRACTED]
- [[at()_4]] - `references` [EXTRACTED]
- [[cases()_1]] - `references` [EXTRACTED]
- [[inside()_4]] - `references` [EXTRACTED]
- [[k_9]] - `defines` [EXTRACTED]
- [[label()_1]] - `references` [EXTRACTED]
- [[patches()]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[query_points()]] - `references` [EXTRACTED]
- [[sample_surface()]] - `references` [EXTRACTED]
- [[shape_28]] - `defines` [EXTRACTED]
- [[size_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_81