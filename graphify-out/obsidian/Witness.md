---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 138"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# Witness

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::Witness` · in [[witness.h]] · [include/fieldgeom/view/witness.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:55)

```cpp
struct Witness {
  Vec3 point;
  Vec3 normal;          // out of the material, of unit length. On an edge: of `patch`
  eval::PatchId patch;  // the 64-bit record of the face it lies on. On an edge: of one of them
  // The face the field named at the point when the witness was made. `patch` is another one
  // only on an edge. Which witnesses are asked for their ends goes by this one, so that a cache
  // filled again after an edit asks the same witnesses as a new cache would.
  eval::PatchId named;
  double bound = 0.0;  // the surface is no farther from `point` than this, mm
  eval::Status status = eval::Status::Unknown;  // of the field's answer at the point
  double footprint = 0.0;  // every point of the surface in its cell is within this of it, mm
  Cell cell;
  std::array<End, 2> ends;  // of its piece, the nearest first
  std::uint8_t ended = 0;   // how many of `ends` count. 0: the piece is the whole disc
  friend bool operator==(const Witness&, const Witness&) = default;
};
```
<!-- context:end -->

## Connections
- [[Cell_3]] - `references` [EXTRACTED]
- [[End]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Status_6]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[array_3]] - `references` [EXTRACTED]
- [[bound_1]] - `defines` [EXTRACTED]
- [[cell_4]] - `defines` [EXTRACTED]
- [[ended]] - `defines` [EXTRACTED]
- [[ends_3]] - `defines` [EXTRACTED]
- [[footprint]] - `defines` [EXTRACTED]
- [[named_1]] - `defines` [EXTRACTED]
- [[normal]] - `defines` [EXTRACTED]
- [[on_piece()]] - `references` [EXTRACTED]
- [[patch_5]] - `defines` [EXTRACTED]
- [[point_4]] - `defines` [EXTRACTED]
- [[status_7]] - `defines` [EXTRACTED]
- [[uint8_t_4]] - `references` [EXTRACTED]
- [[witness.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138