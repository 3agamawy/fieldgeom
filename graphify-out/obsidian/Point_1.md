---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L297"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# Point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:297](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:297)

```cpp
  // The end of an edge, and the curves that end there (curve << 1 | which end).
  struct Point {
    Vec3 x;
    Vec3 normal;
    std::uint32_t name;
    std::vector<std::uint32_t> by;
  };
```
<!-- context:end -->

## Connections
- [[dot-add()_8]] - `calls` [EXTRACTED]
- [[dot-use()_5]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[Points]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_1]] - `defines` [EXTRACTED]
- [[flat()]] - `calls` [EXTRACTED]
- [[name_14]] - `defines` [EXTRACTED]
- [[normal_2]] - `defines` [EXTRACTED]
- [[uint32_t_25]] - `references` [EXTRACTED]
- [[vector_119]] - `references` [EXTRACTED]
- [[x_11]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157