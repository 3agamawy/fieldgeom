---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 158"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# .room()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchRay::room` · in [[patch_ray.cpp]] · [src/brep/patch_ray.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:88)

```cpp
  Control* room(int slot) const {
    thread_local std::vector<Control> all;
    const std::size_t needed = static_cast<std::size_t>(kMostParts + 2) * size_;
    if (all.size() < needed) {
      all.resize(needed);
    }
    return &all[static_cast<std::size_t>(slot) * size_];
  }
```
<!-- context:end -->

## Connections
- [[dot-leaf()_3]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchRay]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158