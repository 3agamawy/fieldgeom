---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 217"
location: "L422"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# .centre()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:422](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:422)

```cpp
  Vec3 centre(std::uint32_t c) const {
    const Cell& k = cells_[c];
    return place(k.x + 0.5 * k.size, k.y + 0.5 * k.size, k.z + 0.5 * k.size);
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()_1]] - `calls` [EXTRACTED]
- [[dot-look()_1]] - `calls` [EXTRACTED]
- [[dot-place()_1]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217