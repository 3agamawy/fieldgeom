---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .usable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:171)

```cpp
  // A use that can be followed: its component was finished before the one that uses it.
  bool usable(std::uint32_t user, const io::Occurrence& o) const {
    return o.component < rank_.size() && rank_[o.component] < rank_[user];
  }
```
<!-- context:end -->

## Connections
- [[dot-component()]] - `calls` [EXTRACTED]
- [[dot-count()_2]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Occurrence]] - `references` [EXTRACTED]
- [[uint32_t_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data