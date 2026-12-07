---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 187"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# near

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:146)

```cpp
  std::uint32_t x = 0, y = 0, z = 0, size = 0;  // in units of the smallest cell
  std::uint32_t child = kNone;                  // the first of eight
  std::uint32_t near = 0, near_count = 0;       // the elements that may reach into it
```
<!-- context:end -->

## Connections
- [[Cell_1]] - `defines` [EXTRACTED]
- [[TEST()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_187