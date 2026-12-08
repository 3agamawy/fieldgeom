---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 9"
location: "L812"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_9
---

# corners_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:812](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:812)

```cpp
  std::unordered_map<std::uint32_t, std::uint32_t> corner_of_;  // by cell
  std::vector<std::uint32_t> cell_of_;                          // by corner
  std::vector<Vec3> corners_;
```
<!-- context:end -->

## Connections
- [[Builder_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_9