---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Surface and Curve Kinds"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# SurfaceKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SurfaceKind` · in [[model.h]] · [include/fieldgeom/brep/model.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:34)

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
- [[Cone]] - `case_of` [EXTRACTED]
- [[Cylinder]] - `case_of` [EXTRACTED]
- [[Extrusion]] - `case_of` [EXTRACTED]
- [[Plane]] - `case_of` [EXTRACTED]
- [[Readerplaceholder_surface()]] - `references` [EXTRACTED]
- [[Revolution]] - `case_of` [EXTRACTED]
- [[Sphere]] - `case_of` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[Torus]] - `case_of` [EXTRACTED]
- [[Unsupported_2]] - `case_of` [EXTRACTED]
- [[is_exact()]] - `references` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[to_string()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds