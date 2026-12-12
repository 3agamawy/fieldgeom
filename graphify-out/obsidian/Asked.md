---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L440"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# Asked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:440](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:440)

```cpp
// What a picture of plan A or plan B asks. As the mesh does: the design's own formula where the
// design is simple or has no faces of its own, and its faces otherwise, because pieces that run
// into each other have seams that the faces do not have.
struct Asked {
  Way way = Way::Formula;
  std::shared_ptr<const compile::Program> program;
};
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Way]] - `references` [EXTRACTED]
- [[asked_of()]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[program_19]] - `defines` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[way_9]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88