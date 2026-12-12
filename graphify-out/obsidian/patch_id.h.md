---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# patch_id.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/patch_id.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h) · 158 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// The provenance record: which surface an answer belongs to (docs/ARCHITECTURE.md, section 9;
// docs/specs/STEPS_1_TO_7.md, step #1). The owner calls it the Face ID.
//
// One whole number of 64 bits, the tuple (surface_role, op_id, parent_a, parent_b):
//
//   bits 63..56  surface_role  what kind of surface this is
//   bits 55..36  op_id         the operation that made it. For a face of today: the node that owns
//   it bits 35..18  parent_a      for a face of today: the node's own face number. The largest
//   value
//                              means that the answer names no face (far from every face)
//   bits 17..0   parent_b      for a face of today: the placement, an index into Program::instances
//
// All bits zero: no surface. THIS LAYOUT IS A BINARY INTERFACE. Saved selections, the service and
// the Python results hold these bits. A role keeps its value for ever, and a new role takes a value
// that was never used. tests/patch_id_test.cpp pins every number in this file.
//
// The evaluator forms a record and never reads one: no distance, bound or status depends on a
// role or on an op_id (step #6).
```

> [!abstract]- Full source (158 lines)
> ```cpp
> // The provenance record: which surface an answer belongs to (docs/ARCHITECTURE.md, section 9;
> // docs/specs/STEPS_1_TO_7.md, step #1). The owner calls it the Face ID.
> //
> // One whole number of 64 bits, the tuple (surface_role, op_id, parent_a, parent_b):
> //
> //   bits 63..56  surface_role  what kind of surface this is
> //   bits 55..36  op_id         the operation that made it. For a face of today: the node that owns
> //   it bits 35..18  parent_a      for a face of today: the node's own face number. The largest
> //   value
> //                              means that the answer names no face (far from every face)
> //   bits 17..0   parent_b      for a face of today: the placement, an index into Program::instances
> //
> // All bits zero: no surface. THIS LAYOUT IS A BINARY INTERFACE. Saved selections, the service and
> // the Python results hold these bits. A role keeps its value for ever, and a new role takes a value
> // that was never used. tests/patch_id_test.cpp pins every number in this file.
> //
> // The evaluator forms a record and never reads one: no distance, bound or status depends on a
> // role or on an op_id (step #6).
> #pragma once
>
> #include <cstdint>
> #include <optional>
> #include <string>
> #include <string_view>
> #include <type_traits>
>
> namespace fg {
>
> enum class SurfaceRole : std::uint8_t {
>   None = 0,
>   // In answers today.
>   ImportedFace = 1,   // a face of an imported solid (a STEP face), in one occurrence
>   PrimitiveFace = 2,  // a face of a shape designed here: a box has six, a cylinder three
>   // Reserved for the feature layer (step 2c): a named face of a design feature, op_id the feature.
>   // The evaluator never gives it out: it does not read features.
>   FeatureFace = 3,
>   // Reserved for Phase 2: a surface that a tool move cut.
>   SweptCut = 16,
>   // Reserved for the zones of a tool assembly (step #13).
>   CuttingFlute = 17,
>   NonCenterCore = 18,
>   NeckRelief = 19,
>   Shank = 20,
>   HolderTaper = 21,
>   // Reserved for M7: a blend between two faces.
>   Blend = 32,
> };
>
> // The name of a role as it is written in JSON, or nullptr for a value that is not a role.
> constexpr const char* role_name(SurfaceRole r) {
>   switch (r) {
>     case SurfaceRole::None:
>       return "none";
>     case SurfaceRole::ImportedFace:
>       return "imported_face";
>     case SurfaceRole::PrimitiveFace:
>       return "primitive_face";
>     case SurfaceRole::FeatureFace:
>       return "feature_face";
>     case SurfaceRole::SweptCut:
>       return "swept_cut";
>     case SurfaceRole::CuttingFlute:
>       return "cutting_flute";
>     case SurfaceRole::NonCenterCore:
>       return "non_center_core";
>     case SurfaceRole::NeckRelief:
>       return "neck_relief";
>     case SurfaceRole::Shank:
>       return "shank";
>     case SurfaceRole::HolderTaper:
>       return "holder_taper";
>     case SurfaceRole::Blend:
>       return "blend";
>   }
>   return nullptr;
> }
> constexpr bool is_role(std::uint8_t value) {
>   return role_name(static_cast<SurfaceRole>(value)) != nullptr;
> }
>
> struct PatchId {
>   static constexpr int kRoleBits = 8;
>   static constexpr int kOpBits = 20;
>   static constexpr int kParentBits = 18;
>   static constexpr std::uint64_t kMaxOp = (std::uint64_t{1} << kOpBits) - 1;          // 1,048,575
>   static constexpr std::uint64_t kMaxParent = (std::uint64_t{1} << kParentBits) - 1;  // 262,143
>   // parent_a of a face of today when the answer names no face. So face numbers end at 262,142.
>   static constexpr std::uint32_t kNoFace = static_cast<std::uint32_t>(kMaxParent);
>
>   std::uint64_t bits = 0;
>
>   constexpr PatchId() = default;
>   // The numbers must be within the limits: see fits(). What is above them is cut off here, so
>   // whoever forms a record checks first (compile::patch_of does, through the compiler's own check).
>   constexpr PatchId(SurfaceRole role, std::uint64_t op_id, std::uint64_t parent_a,
>                     std::uint64_t parent_b)
>       : bits((static_cast<std::uint64_t>(role) << (kOpBits + 2 * kParentBits)) |
>              ((op_id & kMaxOp) << (2 * kParentBits)) | ((parent_a & kMaxParent) << kParentBits) |
>              (parent_b & kMaxParent)) {}
>   static constexpr PatchId from_bits(std::uint64_t bits) {
>     PatchId p;
>     p.bits = bits;
>     return p;
>   }
>   static constexpr bool fits(std::uint64_t op_id, std::uint64_t parent_a, std::uint64_t parent_b) {
>     return op_id <= kMaxOp && parent_a <= kMaxParent && parent_b <= kMaxParent;
>   }
>
>   constexpr SurfaceRole role() const {
>     return static_cast<SurfaceRole>(bits >> (kOpBits + 2 * kParentBits));
>   }
>   constexpr std::uint64_t op_id() const { return (bits >> (2 * kParentBits)) & kMaxOp; }
>   constexpr std::uint32_t parent_a() const {
>     return static_cast<std::uint32_t>((bits >> kParentBits) & kMaxParent);
>   }
>   constexpr std::uint32_t parent_b() const { return static_cast<std::uint32_t>(bits & kMaxParent); }
>
>   // What the three numbers are for a face of today (ImportedFace, PrimitiveFace).
>   constexpr std::uint64_t node() const { return op_id(); }
>   constexpr std::uint32_t face() const { return parent_a(); }
>   constexpr std::uint32_t instance() const { return parent_b(); }
>
>   constexpr bool none() const { return bits == 0; }
>   friend constexpr bool operator==(const PatchId&, const PatchId&) = default;
>   friend constexpr auto operator<=>(const PatchId&, const PatchId&) = default;
> };
> static_assert(sizeof(PatchId) == 8 && alignof(PatchId) == 8);
> static_assert(std::is_trivially_copyable_v<PatchId> && std::is_standard_layout_v<PatchId>);
> static_assert(PatchId::kRoleBits + PatchId::kOpBits + 2 * PatchId::kParentBits == 64);
>
> // The record as text: 16 lower-case hexadecimal digits, the highest first. JSON carries it this
> // way, because a JSON number cannot hold 64 bits in every reader.
> inline std::string to_text(PatchId p) {
>   static constexpr char kDigits[] = "0123456789abcdef";
>   std::string out(16, '0');
>   for (int i = 0; i < 16; ++i) out[i] = kDigits[(p.bits >> (60 - 4 * i)) & 0xF];
>   return out;
> }
> // Refused: anything but 16 hexadecimal digits, and a role that is not one.
> inline std::optional<PatchId> patch_from_text(std::string_view text) {
>   if (text.size() != 16) return std::nullopt;
>   std::uint64_t bits = 0;
>   for (const char c : text) {
>     std::uint64_t digit = 0;
>     if (c >= '0' && c <= '9') {
>       digit = static_cast<std::uint64_t>(c - '0');
>     } else if (c >= 'a' && c <= 'f') {
>       digit = static_cast<std::uint64_t>(c - 'a') + 10;
>     } else {
>       return std::nullopt;
>     }
>     bits = (bits << 4) | digit;
>   }
>   if (!is_role(static_cast<std::uint8_t>(bits >> 56))) return std::nullopt;
>   return PatchId::from_bits(bits);
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[PatchId]] - `contains` [EXTRACTED]
- [[SurfaceRole]] - `contains` [EXTRACTED]
- [[compare.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[dfm.h]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `imports` [EXTRACTED]
- [[field_apart_test.cpp]] - `imports` [EXTRACTED]
- [[is_role()]] - `contains` [EXTRACTED]
- [[optional_6]] - `imports` [EXTRACTED]
- [[patch_from_text()]] - `contains` [EXTRACTED]
- [[patch_id_test.cpp]] - `imports` [EXTRACTED]
- [[profile.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[role_name()]] - `contains` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[to_text()_1]] - `contains` [EXTRACTED]
- [[type_traits]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185