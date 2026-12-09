---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 225"
location: "L302"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# DesignFaces::DesignFaces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces::DesignFaces` · in [[scene.cpp]] · [src/api/scene.cpp:302](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:302)

```cpp
DesignFaces::DesignFaces(std::shared_ptr<const compile::Program> design, unsigned threads,
                         std::shared_ptr<boundary::Memory> memory)
    : design_(std::move(design)),
```
<!-- context:end -->

## Connections
- [[Memory_6]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225