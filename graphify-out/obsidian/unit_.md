---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L934"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# unit_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:934](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:934)

```cpp
  bool only_solids_ = false;  // the shape is imported solids and nothing else
  std::uint32_t units_ = 16;  // smallest cells along the side of the octree, a power of two
  double unit_ = 0.0;         // mm
```
<!-- context:end -->

## Connections
- [[Builder]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179