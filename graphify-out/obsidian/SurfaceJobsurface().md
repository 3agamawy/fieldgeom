---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L346"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# SurfaceJob::surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::surface` · in [[engine.cpp]] · [src/api/engine.cpp:346](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:346)

```cpp
const mesh::Surface& SurfaceJob::surface() const {
  return static_cast<const Impl&>(*core_).surface;
}
```
<!-- context:end -->

## Connections
- [[Surface_7]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159