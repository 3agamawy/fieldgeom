---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 404"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_404
---

# CellWork

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:105](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:105)

```cpp
struct CellWork {
  std::int32_t i = 0, j = 0, k = 0;
  std::vector<std::uint32_t> crossings;
  std::uint32_t point = 0;
};
```
<!-- context:end -->

## Connections
- [[crossings_1]] - `defines` [EXTRACTED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[i_1]] - `defines` [EXTRACTED]
- [[int32_t_5]] - `references` [EXTRACTED]
- [[j_1]] - `defines` [EXTRACTED]
- [[k_8]] - `defines` [EXTRACTED]
- [[point_16]] - `defines` [EXTRACTED]
- [[uint32_t_84]] - `references` [EXTRACTED]
- [[vector_130]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_404