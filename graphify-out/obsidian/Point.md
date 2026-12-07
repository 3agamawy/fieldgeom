---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L280"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# Point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:280](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:280)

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
- [[dot-add()_5]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[Points]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_1]] - `defines` [EXTRACTED]
- [[flat()]] - `calls` [EXTRACTED]
- [[name_29]] - `defines` [EXTRACTED]
- [[normal_5]] - `defines` [EXTRACTED]
- [[uint32_t_47]] - `references` [EXTRACTED]
- [[vector_51]] - `references` [EXTRACTED]
- [[x_16]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89