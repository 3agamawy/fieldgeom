---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 155"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# BoundaryRun

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::BoundaryRun` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:101)

```cpp
// One edge of a face's boundary, run the way its loop runs it.
struct BoundaryRun {
  std::function<bool(double, Vec3&)> at;  // the point at t, from 0 at the start to 1 at the end
  int steps = 16;                         // how many equal steps show its shape
};
```
<!-- context:end -->

## Connections
- [[dot-follow()_1]] - `references` [EXTRACTED]
- [[dot-run()_15]] - `references` [EXTRACTED]
- [[dot-walk()_2]] - `references` [EXTRACTED]
- [[PatchFacebuild()]] - `references` [EXTRACTED]
- [[at_8]] - `defines` [EXTRACTED]
- [[function_3]] - `references` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[steps_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155