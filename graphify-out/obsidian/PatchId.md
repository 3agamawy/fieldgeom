---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# PatchId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::PatchId` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:81)

```cpp
struct PatchId {
  static constexpr int kRoleBits = 8;
  static constexpr int kOpBits = 20;
  static constexpr int kParentBits = 18;
  static constexpr std::uint64_t kMaxOp = (std::uint64_t{1} << kOpBits) - 1;          // 1,048,575
  static constexpr std::uint64_t kMaxParent = (std::uint64_t{1} << kParentBits) - 1;  // 262,143
  // parent_a of a face of today when the answer names no face. So face numbers end at 262,142.
  static constexpr std::uint32_t kNoFace = static_cast<std::uint32_t>(kMaxParent);

  std::uint64_t bits = 0;

  constexpr PatchId() = default;
  // The numbers must be within the limits: see fits(). What is above them is cut off here, so
  // whoever forms a record checks first (compile::patch_of does, through the compiler's own check).
  constexpr PatchId(SurfaceRole role, std::uint64_t op_id, std::uint64_t parent_a,
                    std::uint64_t parent_b)
      : bits((static_cast<std::uint64_t>(role) << (kOpBits + 2 * kParentBits)) |
             ((op_id & kMaxOp) << (2 * kParentBits)) | ((parent_a & kMaxParent) << kParentBits) |
             (parent_b & kMaxParent)) {}
  static constexpr PatchId from_bits(std::uint64_t bits) {
    PatchId p;
    p.bits = bits;
    return p;
  }
  static constexpr bool fits(std::uint64_t op_id, std::uint64_t parent_a, std::uint64_t parent_b) {
    return op_id <= kMaxOp && parent_a <= kMaxParent && parent_b <= kMaxParent;
  }

  constexpr SurfaceRole role() const {
    return static_cast<SurfaceRole>(bits >> (kOpBits + 2 * kParentBits));
  }
  constexpr std::uint64_t op_id() const { return (bits >> (2 * kParentBits)) & kMaxOp; }
  constexpr std::uint32_t parent_a() const {
    return static_cast<std::uint32_t>((bits >> kParentBits) & kMaxParent);
  }
  constexpr std::uint32_t parent_b() const { return static_cast<std::uint32_t>(bits & kMaxParent); }

  // What the three numbers are for a face of today (ImportedFace, PrimitiveFace).
  constexpr std::uint64_t node() const { return op_id(); }
  constexpr std::uint32_t face() const { return parent_a(); }
  constexpr std::uint32_t instance() const { return parent_b(); }

  constexpr bool none() const { return bits == 0; }
  friend constexpr bool operator==(const PatchId&, const PatchId&) = default;
  friend constexpr auto operator<=>(const PatchId&, const PatchId&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-PatchId()]] - `method` [EXTRACTED]
- [[dot-face()_5]] - `method` [EXTRACTED]
- [[dot-fits()]] - `method` [EXTRACTED]
- [[dot-from_bits()]] - `method` [EXTRACTED]
- [[dot-instance()]] - `method` [EXTRACTED]
- [[dot-key()_2]] - `references` [EXTRACTED]
- [[dot-list()_3]] - `references` [EXTRACTED]
- [[dot-node()_1]] - `method` [EXTRACTED]
- [[dot-none()]] - `method` [EXTRACTED]
- [[dot-op_id()]] - `method` [EXTRACTED]
- [[dot-parent_a()]] - `method` [EXTRACTED]
- [[dot-parent_b()]] - `method` [EXTRACTED]
- [[dot-role()_1]] - `method` [EXTRACTED]
- [[Closest]] - `references` [EXTRACTED]
- [[Corner]] - `references` [EXTRACTED]
- [[Crease]] - `references` [EXTRACTED]
- [[CreasePoint]] - `references` [EXTRACTED]
- [[Crossing_2]] - `references` [EXTRACTED]
- [[Crossing_1]] - `references` [EXTRACTED]
- [[Curvature]] - `references` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[EdgePoint]] - `references` [EXTRACTED]
- [[ExportMesh]] - `references` [EXTRACTED]
- [[FaceCover]] - `references` [EXTRACTED]
- [[FaceReach]] - `references` [EXTRACTED]
- [[PatchTable]] - `references` [EXTRACTED]
- [[PatchTableindex()]] - `references` [EXTRACTED]
- [[RoundStatus]] - `references` [EXTRACTED]
- [[Sample_1]] - `references` [EXTRACTED]
- [[Sheet]] - `references` [EXTRACTED]
- [[Stockmove_of()]] - `references` [EXTRACTED]
- [[Stockzone_of()]] - `references` [EXTRACTED]
- [[TEST()_21]] - `references` [EXTRACTED]
- [[ThinWall]] - `references` [EXTRACTED]
- [[Wall]] - `references` [EXTRACTED]
- [[Watch]] - `references` [EXTRACTED]
- [[Witness]] - `references` [EXTRACTED]
- [[add()_2]] - `references` [EXTRACTED]
- [[bits]] - `defines` [EXTRACTED]
- [[coverage()_1]] - `references` [EXTRACTED]
- [[describe()_3]] - `references` [EXTRACTED]
- [[design_face_json()]] - `references` [EXTRACTED]
- [[face_geometry()]] - `references` [EXTRACTED]
- [[face_json()]] - `references` [EXTRACTED]
- [[faces_of()_1]] - `references` [EXTRACTED]
- [[feature_json()]] - `references` [EXTRACTED]
- [[kMaxOp]] - `defines` [EXTRACTED]
- [[kMaxParent]] - `defines` [EXTRACTED]
- [[kNoFace]] - `defines` [EXTRACTED]
- [[kOpBits]] - `defines` [EXTRACTED]
- [[kParentBits]] - `defines` [EXTRACTED]
- [[kRoleBits]] - `defines` [EXTRACTED]
- [[key()_1]] - `references` [EXTRACTED]
- [[patch_from_json()]] - `references` [EXTRACTED]
- [[patch_from_text()]] - `references` [EXTRACTED]
- [[patch_id.h]] - `contains` [EXTRACTED]
- [[patch_json()]] - `references` [EXTRACTED]
- [[patch_json()_1]] - `references` [EXTRACTED]
- [[patch_of()]] - `references` [EXTRACTED]
- [[points_of()_1]] - `references` [EXTRACTED]
- [[put()_2]] - `references` [EXTRACTED]
- [[put_face()]] - `references` [EXTRACTED]
- [[same_face()]] - `references` [EXTRACTED]
- [[to_model()]] - `references` [EXTRACTED]
- [[to_text()_1]] - `references` [EXTRACTED]
- [[touch()_1]] - `references` [EXTRACTED]
- [[uint32_t_101]] - `references` [EXTRACTED]
- [[uint64_t_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57