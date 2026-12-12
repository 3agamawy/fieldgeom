---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 77"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_77
---

# .at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:106](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:106)

```cpp
  const io::Component* at(std::uint32_t c) const {
    const std::vector<io::Component>& all = s_.import.assembly.components;
    return c < all.size() ? &all[c] : nullptr;
  }
```
<!-- context:end -->

## Connections
- [[dot-component()]] - `calls` [EXTRACTED]
- [[dot-count()_3]] - `calls` [EXTRACTED]
- [[Builder_4]] - `method` [EXTRACTED]
- [[Component]] - `references` [EXTRACTED]
- [[uint32_t_106]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_77