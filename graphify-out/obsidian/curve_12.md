---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 241"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# curve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:89)

```cpp
  // Revolution, Extrusion: the curve that is swept, an index into Model::curves. A revolution
  // turns it about the frame's z axis, and its normal is (the way it turns) x (the way the curve
  // runs). An extrusion moves it along the frame's z, and its normal is (the way the curve runs)
  // x z.
  std::uint32_t curve = kNoIndex;
```
<!-- context:end -->

## Connections
- [[Surface]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241