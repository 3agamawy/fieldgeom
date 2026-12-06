---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L19"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# add_capped()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:19](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:19)

```cpp
std::uint64_t add_capped(std::uint64_t a, std::uint64_t b) { return std::min(kCountLimit, a + b); }
```
<!-- context:end -->

## Connections
- [[dot-count()_2]] - `calls` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data