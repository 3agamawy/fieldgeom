---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L560"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:560](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:560)

```cpp
  void box(std::uint32_t kind, const Box3& b, std::uint32_t face) {
    head(kind, 0, 0, face);
    numbers_of_box(b, c_);
    cost += 1;
  }
```
<!-- context:end -->

## Connections
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[dot-head()]] - `calls` [EXTRACTED]
- [[dot-numbers_of_box()]] - `calls` [EXTRACTED]
- [[dot-write()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89