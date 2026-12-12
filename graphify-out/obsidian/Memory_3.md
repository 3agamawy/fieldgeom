---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L173"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# Memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:173](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:173)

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
- [[Sample_23]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[index_1]] - `defines` [EXTRACTED]
- [[samples_2]] - `defines` [EXTRACTED]
- [[uint32_t_76]] - `references` [EXTRACTED]
- [[unordered_map_4]] - `references` [EXTRACTED]
- [[vector_107]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263