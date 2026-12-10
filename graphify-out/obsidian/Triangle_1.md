---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 298"
location: "L819"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_298
---

# Triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:819](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:819)

```cpp
  struct Triangle {
    std::array<std::uint32_t, 3> c;  // corners
    std::uint32_t crossing;
    bool suspect = false;
  };
```
<!-- context:end -->

## Connections
- [[dot-write()_2]] - `references` [EXTRACTED]
- [[Builder]] - `contains` [EXTRACTED]
- [[array_10]] - `references` [EXTRACTED]
- [[c_6]] - `defines` [EXTRACTED]
- [[crossing_3]] - `defines` [EXTRACTED]
- [[suspect_1]] - `defines` [EXTRACTED]
- [[uint32_t_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_298