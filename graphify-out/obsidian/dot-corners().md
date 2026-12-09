---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .corners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:115)

```cpp
  Triangle corners(std::uint32_t t) const {
    return {place_of_[s_.triangles[3 * t]], place_of_[s_.triangles[3 * t + 1]],
            place_of_[s_.triangles[3 * t + 2]]};
  }
```
<!-- context:end -->

## Connections
- [[dot-inwards()]] - `calls` [EXTRACTED]
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[dot-write()]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[Triangle_2]] - `references` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145