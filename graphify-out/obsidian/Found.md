---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 296"
location: "L669"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_296
---

# Found

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:669](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:669)

```cpp
  // A place where the nearest point may be.
  struct Found {
    double lo;
    double hi;
    Vec3 at;
    Vec3 normal;
    double u, v;
    int side;
  };
```
<!-- context:end -->

## Connections
- [[dot-add()_11]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_23]] - `defines` [EXTRACTED]
- [[hi_11]] - `defines` [EXTRACTED]
- [[lo_12]] - `defines` [EXTRACTED]
- [[normal_4]] - `defines` [EXTRACTED]
- [[side_11]] - `defines` [EXTRACTED]
- [[u_3]] - `defines` [EXTRACTED]
- [[v_6]] - `defines` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_296