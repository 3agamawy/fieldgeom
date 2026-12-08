---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 279"
location: "L107"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# Patch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Patch` · in [[prim_support.h]] · [tests/prim_support.h:107](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:107)

```cpp
// The surface as patches (u, v) in [0, 1]^2 -> point, for the brute-force search. lu and lv bound
// the length of a patch along u and along v.
struct Patch {
  std::function<Vec3(double, double)> at;
  double lu;
  double lv;
};
```
<!-- context:end -->

## Connections
- [[TEST()_6]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_10]] - `defines` [EXTRACTED]
- [[ball()]] - `references` [EXTRACTED]
- [[function_4]] - `references` [EXTRACTED]
- [[lu]] - `defines` [EXTRACTED]
- [[lv]] - `defines` [EXTRACTED]
- [[patches()]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[rect()]] - `references` [EXTRACTED]
- [[turned()_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279