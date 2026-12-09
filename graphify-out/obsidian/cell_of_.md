---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L914"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# cell_of_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:914](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:914)

```cpp
  std::unordered_map<std::uint32_t, std::uint32_t> corner_of_;  // by cell
  std::vector<std::uint32_t> cell_of_;                          // by corner
```
<!-- context:end -->

## Connections
- [[Builder]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179