---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# .build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:99](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:99)

```cpp
  // Prepares solid number `solid` of the model. `tolerance` is the largest gap measured in it
  // (brep::check), in mm. Reports what it cannot evaluate:
  //   face_set.bound_only (warning): a face is kept as a box
  //   face_set.unbounded (error): a face has no box either
  //   face_set.open (error): the solid is not closed, so it has no inside
  //   face_set.inside_out (warning): the solid is read the other way round
  //   face_set.crossing (warning): the surface passes through itself, and the solid is read as
  //     one body. Only looked for in solids with freeform faces, at a fixed number of places: when
  //     nothing is found, nothing is proven
  // Never returns null.
  static std::shared_ptr<const FaceSet> build(const Model& model, std::uint32_t solid,
                                              double tolerance, Diagnostics& diagnostics);
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17