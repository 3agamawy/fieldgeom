---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 116"
location: "L791"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# Triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:791](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:791)

```cpp
  struct Triangle {
    std::array<std::uint32_t, 3> c;  // corners
    std::uint32_t crossing;
    bool suspect = false;
  };
```
<!-- context:end -->

## Connections
- [[Builder]] - `contains` [EXTRACTED]
- [[array_4]] - `references` [EXTRACTED]
- [[c_1]] - `defines` [EXTRACTED]
- [[crossing_2]] - `defines` [EXTRACTED]
- [[suspect]] - `defines` [EXTRACTED]
- [[uint32_t_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116