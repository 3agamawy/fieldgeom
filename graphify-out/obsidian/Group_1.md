---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 449"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_449
---

# Group

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:76)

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
- [[Shape_18]] - `references` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]
- [[leaf_19]] - `defines` [EXTRACTED]
- [[shape_25]] - `defines` [EXTRACTED]
- [[uint32_t_74]] - `references` [EXTRACTED]
- [[used_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_449