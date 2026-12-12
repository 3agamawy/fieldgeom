---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# recognise.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/feature/recognise.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h) · 115 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Round features of an imported solid (docs/specs/PHASE_1_5.md, #23). A STEP file holds faces,
// and nothing in it says "this is a hole". Here the cylinders and cones of one solid are read as
// what they are on the part: a hole, a countersink, a conical seat, a boss, or a round wall that
// is none of these. Nothing is modelled and nothing is repaired: the file is read, and the solid's
// own field is asked where the reading needs a second opinion.
//
// How a round wall is read:
//   1. Faces that lie on one cylinder or one cone (the same axis, the same radius at every height)
//      and face the same way are one wall, however many faces the file cut it into.
//   2. Which side the material is on comes from the orientation of the faces in the file, and is
//      checked against the sign of the field on both sides. A wall with the material outside is a
//      hole. One with the material inside is a boss, a pin or a spigot. A round rim alone never
//      decides it.
//   3. A wall is whole when its only borders are two circles about its axis (or one circle and
//      the apex of a cone) and it is there all the way round. Otherwise it is cut by something:
//      a hole that crosses it, a face that is not square to it, or it only goes part of the way
//      round, as a rounded corner or the end of a slot does.
//   4. What is at each end comes from the face on the other side of the rim: a flat face that
//      goes on outside the rim (the wall opens on it, or stands on it), a flat face inside the rim
//      (a floor, or the top of a boss), a cone, or something else.
//
// Every wall gets one entry with a state. `recognized`: it is what its kind says, with every
// check passed. `ambiguous`: it may be, and something speaks against it or cannot be decided.
// `unsupported`: it is round, and it is not one of the kinds that are read here. The reason says
// which check it was. An entry that is not `recognized` is never edited
// (fieldgeom/feature/edit.h).
```

> [!abstract]- Full source (115 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Round features of an imported solid (docs/specs/PHASE_1_5.md, #23). A STEP file holds faces,
> // and nothing in it says "this is a hole". Here the cylinders and cones of one solid are read as
> // what they are on the part: a hole, a countersink, a conical seat, a boss, or a round wall that
> // is none of these. Nothing is modelled and nothing is repaired: the file is read, and the solid's
> // own field is asked where the reading needs a second opinion.
> //
> // How a round wall is read:
> //   1. Faces that lie on one cylinder or one cone (the same axis, the same radius at every height)
> //      and face the same way are one wall, however many faces the file cut it into.
> //   2. Which side the material is on comes from the orientation of the faces in the file, and is
> //      checked against the sign of the field on both sides. A wall with the material outside is a
> //      hole. One with the material inside is a boss, a pin or a spigot. A round rim alone never
> //      decides it.
> //   3. A wall is whole when its only borders are two circles about its axis (or one circle and
> //      the apex of a cone) and it is there all the way round. Otherwise it is cut by something:
> //      a hole that crosses it, a face that is not square to it, or it only goes part of the way
> //      round, as a rounded corner or the end of a slot does.
> //   4. What is at each end comes from the face on the other side of the rim: a flat face that
> //      goes on outside the rim (the wall opens on it, or stands on it), a flat face inside the rim
> //      (a floor, or the top of a boss), a cone, or something else.
> //
> // Every wall gets one entry with a state. `recognized`: it is what its kind says, with every
> // check passed. `ambiguous`: it may be, and something speaks against it or cannot be decided.
> // `unsupported`: it is round, and it is not one of the kinds that are read here. The reason says
> // which check it was. An entry that is not `recognized` is never edited
> // (fieldgeom/feature/edit.h).
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::feature {
>
> enum class RoundKind : std::uint8_t {
>   Hole,         // a cylinder with the material outside, all the way round
>   Countersink,  // a cone that widens from a hole to the face the hole opens on
>   Seat,         // a cone between a wider and a narrower hole on one axis
>   Boss,         // a cylinder with the material inside, all the way round: a boss, pin or spigot
>   Cone,         // any other conical wall
>   RoundWall,    // a wall that does not go all the way round: a rounded corner, the end of a slot
> };
> std::string_view round_kind_name(RoundKind);
>
> enum class Recognition : std::uint8_t { Recognized, Ambiguous, Unsupported };
> std::string_view recognition_name(Recognition);
>
> // What is at one end of a wall.
> enum class RoundEnd : std::uint8_t {
>   Open,     // a flat face square to the axis goes on outside the rim: a hole opens on it, a boss
>             // stands on it
>   Flat,     // a flat face square to the axis fills the rim: the floor of a hole, the top of a boss
>   Step,     // a flat face inside the rim that does not fill it: a step, or a smaller hole in it
>   Widens,   // a cone on the same axis that widens away from the wall
>   Narrows,  // a cone on the same axis that narrows away from the wall
>   Wall,     // a cone's end: the cylinder it runs into, of the rim's own radius
>   Apex,     // a cone's end: its apex
>   Other,    // anything else: a face that is not flat or not square to the axis, or several kinds
> };
> std::string_view round_end_name(RoundEnd);
>
> inline constexpr std::uint32_t kNoFeature = 0xffffffffU;
>
> struct RoundFeature {
>   RoundKind kind = RoundKind::RoundWall;
>   Recognition state = Recognition::Unsupported;
>   std::string reason;     // empty when recognized
>   bool material = false;  // true: the material is inside the wall (a boss). false: a void
>   // The wall runs from `from` to `to`, both on its axis, with radius `radius` at `from` and
>   // `radius_to` at `to`. For a hole with one open end, `to` is the open end. For a cone, `from`
>   // is the narrow end.
>   Vec3 from;
>   Vec3 to;
>   double radius = 0.0;
>   double radius_to = 0.0;
>   RoundEnd end_from = RoundEnd::Other;
>   RoundEnd end_to = RoundEnd::Other;
>   bool through = false;                   // a hole: open at both ends
>   double round = 0.0;                     // how much of the way round the wall goes, 0 to 1
>   std::vector<std::uint32_t> faces;       // the wall: indices into Model::faces, increasing
>   std::vector<std::uint32_t> faces_from;  // the faces on the other side of the rim at `from`
>   std::vector<std::uint32_t> faces_to;
>   std::uint32_t of = kNoFeature;  // a countersink or a seat: the entry of its hole in the list
>   friend bool operator==(const RoundFeature&, const RoundFeature&) = default;
> };
>
> struct RoundFeatures {
>   std::vector<RoundFeature> list;  // by the lowest face number of each wall
>   std::uint32_t recognized = 0;
>   std::uint32_t ambiguous = 0;
>   std::uint32_t unsupported = 0;
>   std::uint64_t asked = 0;  // questions put to the solid's field
>   friend bool operator==(const RoundFeatures&, const RoundFeatures&) = default;
> };
>
> // The round features of solid number `solid` of the model. `set` is that solid, prepared.
> RoundFeatures recognise(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set);
>
> // One entry and the whole list as JSON: what the command line, the API, Python and the service
> // all give.
> void write_json(const RoundFeature& feature, JsonWriter& w);
> void write_json(const RoundFeatures& features, JsonWriter& w);
> // The members of one entry without the braces round them, for a caller that writes more members
> // into the same object (fieldgeom/api/document.h).
> void write_members(const RoundFeature& feature, JsonWriter& w);
>
> }  // namespace fg::feature
> ```
<!-- context:end -->

## Connections
- [[Recognition]] - `contains` [EXTRACTED]
- [[RoundEnd]] - `contains` [EXTRACTED]
- [[RoundFeature]] - `contains` [EXTRACTED]
- [[RoundFeatures]] - `contains` [EXTRACTED]
- [[RoundKind]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[model_37]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[recognise.cpp]] - `imports` [EXTRACTED]
- [[recognise_test.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185