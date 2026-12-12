---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L668"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# Found

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:668](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:668)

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
- [[dot-add()_17]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_37]] - `defines` [EXTRACTED]
- [[hi_3]] - `defines` [EXTRACTED]
- [[lo_3]] - `defines` [EXTRACTED]
- [[normal_2]] - `defines` [EXTRACTED]
- [[side_9]] - `defines` [EXTRACTED]
- [[u_4]] - `defines` [EXTRACTED]
- [[v_7]] - `defines` [EXTRACTED]
- [[vector_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153