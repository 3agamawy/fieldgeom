---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L659"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# .size_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:659](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:659)

```cpp
  double size_of(std::size_t corner) const { return unit_ * cells_[cell_of_[corner]].size; }
```
<!-- context:end -->

## Connections
- [[dot-place_corners()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[size_t_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263