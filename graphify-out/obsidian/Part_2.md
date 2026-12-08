---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 158"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# Part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchRay::Part` · in [[patch_ray.cpp]] · [src/brep/patch_ray.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:80)

```cpp
  // A part of a leaf that was made larger by its collar, in shares of it.
  struct Part {
    double s0, s1, t0, t1;
    int depth;
  };
```
<!-- context:end -->

## Connections
- [[PatchRay]] - `contains` [EXTRACTED]
- [[depth_1]] - `defines` [EXTRACTED]
- [[s0]] - `defines` [EXTRACTED]
- [[s1_1]] - `defines` [EXTRACTED]
- [[t0_2]] - `defines` [EXTRACTED]
- [[t1_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158