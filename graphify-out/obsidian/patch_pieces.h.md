---
source_file: "src/brep/patch_pieces.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# patch_pieces.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/patch_pieces.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.h) · 37 lines

Recent commits:

- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Cuts a freeform face into the pieces of brick_patch.h. Internal to src/brep.
```

> [!abstract]- Full source (37 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Cuts a freeform face into the pieces of brick_patch.h. Internal to src/brep.
> #pragma once
>
> #include <cstdint>
> #include <vector>
>
> #include "fieldgeom/brep/brick_patch.h"
> #include "fieldgeom/brep/patch.h"
> #include "fieldgeom/core/ivec.h"
>
> namespace fg::brep {
>
> // A part of a face: what stands below one place of the tree.
> struct PartOfFace {
>   std::uint32_t tree = 0;  // as PieceNode::child
>   double error = 0.0;      // the face is within this of its pieces, float32 included
>   Box3 box;
> };
>
> struct Pieces {
>   std::vector<brick::Piece> all;
>   std::vector<brick::PieceNode> tree;
>   std::vector<brick::TrimSide> sides;
>   std::vector<brick::TrimNode> nodes;
>   // Of the last face.
>   std::vector<PartOfFace> parts;
>   std::vector<Box3> rest;  // what no piece stands for
> };
>
> // Adds the pieces of a face. `sense`: +1 when the surface's normal points out of the solid, -1 when
> // into it. `mid`: what the boxes of the tree are written about. `solid`: the size of the solid.
> void cut_into_pieces(const PatchFace& face, double sense, const Vec3& mid, double solid,
>                      Pieces& out);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[PartOfFace]] - `contains` [EXTRACTED]
- [[Pieces]] - `contains` [EXTRACTED]
- [[brick_patch.h]] - `imports` [EXTRACTED]
- [[bricks_build.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_pieces.cpp]] - `imports` [EXTRACTED]
- [[patch_test.cpp]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185