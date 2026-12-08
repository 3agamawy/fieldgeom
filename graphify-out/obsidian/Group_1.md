---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 25"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# Group

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:83)

```cpp
struct Group {  // shapes that are joined, or cut away, by one operation
  std::uint32_t leaf = 0;
  Shape shape;
  bool used = false;
};
```
<!-- context:end -->

## Connections
- [[dot-Plates()]] - `references` [EXTRACTED]
- [[Plates]] - `references` [EXTRACTED]
- [[Shape_1]] - `references` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]
- [[leaf_7]] - `defines` [EXTRACTED]
- [[shape_17]] - `defines` [EXTRACTED]
- [[uint32_t_39]] - `references` [EXTRACTED]
- [[used_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25