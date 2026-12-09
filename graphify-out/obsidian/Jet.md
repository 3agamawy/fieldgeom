---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 116"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# Jet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::patch::Jet` · in [[patch_math.h]] · [src/brep/patch_math.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:38)

```cpp
// The numerator and weight at a place of a patch, with their derivatives.
struct Jet {
  Control at, u, v, uu, uv, vv;
};
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[at_3]] - `defines` [EXTRACTED]
- [[divided()]] - `references` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[low_point()]] - `references` [EXTRACTED]
- [[one_low_point()]] - `references` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]
- [[u_1]] - `defines` [EXTRACTED]
- [[uu_1]] - `defines` [EXTRACTED]
- [[uv_1]] - `defines` [EXTRACTED]
- [[v_4]] - `defines` [EXTRACTED]
- [[vv_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116