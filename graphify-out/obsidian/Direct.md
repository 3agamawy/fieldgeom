---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 313"
location: "L374"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_313
---

# Direct

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:374](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:374)

```cpp
  struct Direct {
    std::unique_ptr<api::DirectJob> job;
    double seconds = 0.0;
  };
```
<!-- context:end -->

## Connections
- [[Bench]] - `method` [EXTRACTED]
- [[Camera_6]] - `references` [EXTRACTED]
- [[DirectJob]] - `references` [EXTRACTED]
- [[Occupancy]] - `references` [EXTRACTED]
- [[Scene_23]] - `references` [EXTRACTED]
- [[job_1]] - `defines` [EXTRACTED]
- [[seconds_3]] - `defines` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[since()_5]] - `calls` [EXTRACTED]
- [[unique_ptr_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_313