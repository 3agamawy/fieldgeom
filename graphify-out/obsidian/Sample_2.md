---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# Sample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::Sample` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:117](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:117)

```cpp
  struct Sample {
    double t = 0.0;
    double at[2] = {0.0, 0.0};
    double e = 0.0, f = 0.0, g = 0.0;  // how long steps in u and v are on the surface here
    double off = 0.0;  // how far the boundary strays up to the next sample, in scaled parameters
  };
```
<!-- context:end -->

## Connections
- [[dot-add()_14]] - `references` [EXTRACTED]
- [[dot-settle()_2]] - `references` [EXTRACTED]
- [[dot-simplify()]] - `references` [EXTRACTED]
- [[dot-stray()]] - `references` [EXTRACTED]
- [[dot-to_its_side()]] - `references` [EXTRACTED]
- [[dot-walk()_2]] - `references` [EXTRACTED]
- [[PatchTracer]] - `contains` [EXTRACTED]
- [[at_10]] - `defines` [EXTRACTED]
- [[e_1]] - `defines` [EXTRACTED]
- [[f_1]] - `defines` [EXTRACTED]
- [[g_1]] - `defines` [EXTRACTED]
- [[off_2]] - `defines` [EXTRACTED]
- [[t_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155