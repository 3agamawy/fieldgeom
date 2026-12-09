---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L346"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# beside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:346](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:346)

```cpp
// How far from a place of a surface that passes through itself its two sides are asked.
double beside(const FaceSet::Data& d) {
  return 1e-6 + 32.0 * d.info.tolerance + 4e-9 * (1.0 + d.reach);
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeton_crossing_surface()]] - `calls` [EXTRACTED]
- [[boundary_at()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17