---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:103)

```cpp
  const io::Component* at(std::uint32_t c) const {
    const std::vector<io::Component>& all = s_.import.assembly.components;
    return c < all.size() ? &all[c] : nullptr;
  }
```
<!-- context:end -->

## Connections
- [[dot-component()]] - `calls` [EXTRACTED]
- [[dot-count()_2]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Component]] - `references` [EXTRACTED]
- [[extent_of()]] - `calls` [INFERRED]
- [[uint32_t_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data