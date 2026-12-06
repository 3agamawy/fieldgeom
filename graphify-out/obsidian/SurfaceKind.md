---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Damage Records"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Damage_Records
---

# SurfaceKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SurfaceKind` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:35)

```cpp
enum class SurfaceKind : std::uint8_t {
  Plane,
  Cylinder,
  Cone,
  Sphere,
  Torus,  // these five are exact
  BSpline,
  Revolution,
  Extrusion,   // recognized, read in P5
  Unsupported  // anything else, or one of the above with invalid values
};
```
<!-- context:end -->

## Connections
- [[BSpline_1]] - `case_of` [EXTRACTED]
- [[Cone_3]] - `case_of` [EXTRACTED]
- [[Cylinder_3]] - `case_of` [EXTRACTED]
- [[Extrusion]] - `case_of` [EXTRACTED]
- [[Plane_5]] - `case_of` [EXTRACTED]
- [[Readerplaceholder_surface()]] - `references` [EXTRACTED]
- [[Revolution]] - `case_of` [EXTRACTED]
- [[Sphere_3]] - `case_of` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Torus_3]] - `case_of` [EXTRACTED]
- [[Unsupported_4]] - `case_of` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[random_surface()]] - `references` [EXTRACTED]
- [[to_string()_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Damage_Records