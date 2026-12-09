---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# Memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:136)

```cpp
  struct Memory {
    std::unordered_map<Vec3, std::uint32_t, Hash> index;
    std::vector<eval::Sample> samples;
  };
```
<!-- context:end -->

## Connections
- [[Field]] - `contains` [EXTRACTED]
- [[Hash]] - `references` [EXTRACTED]
- [[Sample_17]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[index_1]] - `defines` [EXTRACTED]
- [[samples_3]] - `defines` [EXTRACTED]
- [[uint32_t_28]] - `references` [EXTRACTED]
- [[unordered_map_3]] - `references` [EXTRACTED]
- [[vector_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263