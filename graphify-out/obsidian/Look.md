---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 158"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# Look

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_ray.cpp]] · [src/brep/patch_ray.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:84)

```cpp
  enum class Look { Nothing, Found, Unsure, Cut };
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[Cut_3]] - `case_of` [EXTRACTED]
- [[Found_6]] - `case_of` [EXTRACTED]
- [[Nothing]] - `case_of` [EXTRACTED]
- [[PatchCrossing]] - `references` [EXTRACTED]
- [[PatchRay]] - `method` [EXTRACTED]
- [[Unsure]] - `case_of` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_158