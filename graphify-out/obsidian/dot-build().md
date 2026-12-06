---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Product Readiness and Identity"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# .build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:77](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:77)

```cpp
  // Prepares solid number `solid` of the model. `tolerance` is the largest gap measured in it
  // (brep::check), in mm. Reports what it cannot evaluate:
  //   face_set.bound_only (warning): a face is kept as a box
  //   face_set.unbounded (error): a face has no box either
  //   face_set.open (error): the solid is not closed, so it has no inside
  //   face_set.inside_out (warning): the solid is read the other way round
  // Never returns null.
  static std::shared_ptr<const FaceSet> build(const Model& model, std::uint32_t solid,
                                              double tolerance, Diagnostics& diagnostics);
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity