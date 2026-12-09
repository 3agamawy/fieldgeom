---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 169"
location: "L339"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# .centre()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:339](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:339)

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
- [[Builder_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169