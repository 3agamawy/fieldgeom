---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L845"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# Triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:845](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:845)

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
- [[array_6]] - `references` [EXTRACTED]
- [[c_1]] - `defines` [EXTRACTED]
- [[crossing_3]] - `defines` [EXTRACTED]
- [[suspect_1]] - `defines` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179