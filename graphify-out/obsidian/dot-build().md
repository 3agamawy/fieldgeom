---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# .build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:111)

```cpp
  // Prepares solid number `solid` of the model. `tolerance` is the largest gap measured in it
  // (brep::check), in mm. Reports what it cannot evaluate:
  //   face_set.bound_only (warning): a face is kept as a box
  //   face_set.unbounded (error): a face has no box either
  //   face_set.open (error): the solid is not closed, so it has no inside
  //   face_set.inside_out (warning): the solid is read the other way round
  //   face_set.crossing (warning): the surface passes through itself, and the solid is read as
  //     one body. Looked for in every solid, or only in those with freeform faces
  //     (FaceSetOptions::overlap), at a fixed number of places on the faces and in the box: when
  //     nothing is found, nothing is proven. Flat pieces that lie on top of each other count;
  //     a solid that touches itself along a line (an edge it has there) does not
  // Never returns null.
  static std::shared_ptr<const FaceSet> build(const Model& model, std::uint32_t solid,
                                              double tolerance, Diagnostics& diagnostics,
                                              const FaceSetOptions& options = {});
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17