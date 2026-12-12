---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 313"
location: "L360"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_313
---

# Mesh

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:360](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:360)

```cpp
  struct Mesh {
    std::unique_ptr<api::SurfaceJob> job;
    double seconds = 0.0;
  };
```
<!-- context:end -->

## Connections
- [[Bench]] - `method` [EXTRACTED]
- [[Scene_24]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `references` [EXTRACTED]
- [[job_2]] - `defines` [EXTRACTED]
- [[seconds_5]] - `defines` [EXTRACTED]
- [[shared_ptr_31]] - `references` [EXTRACTED]
- [[since()_7]] - `calls` [EXTRACTED]
- [[unique_ptr_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_313