---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 298"
location: "L793"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_298
---

# Triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:793](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:793)

```cpp
  struct Triangle {
    std::array<std::uint32_t, 3> c;  // corners
    std::uint32_t crossing;
    bool suspect = false;
  };
```
<!-- context:end -->

## Connections
- [[Builder_1]] - `contains` [EXTRACTED]
- [[array_11]] - `references` [EXTRACTED]
- [[c_3]] - `defines` [EXTRACTED]
- [[crossing_3]] - `defines` [EXTRACTED]
- [[suspect_1]] - `defines` [EXTRACTED]
- [[uint32_t_76]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_298