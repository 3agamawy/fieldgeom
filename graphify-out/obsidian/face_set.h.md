---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# face_set.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/face_set.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h) · 161 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `22baa4db7` · face set: search every solid for a surface through itself, the old way kept
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card
- 2026-12-05 · `dd8be2a65` · brep: a face set carries the content id of its solid
- 2026-12-05 · `72ee32b51` · brep: the face set, the field of an imported solid (P2 steps 3 to 8, 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// One imported solid, prepared for distance queries (docs/ARCHITECTURE.md, section 4). The solid
// is read as the file states it: every face is its surface, trimmed by its own edge curves.
// Nothing is repaired. What cannot be evaluated exactly is kept as a box, and a query near such a
// box says that it does not know.
//
// A FaceSet never changes after it is built, and any number of threads may query it at once.
```

> [!abstract]- Full source (161 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // One imported solid, prepared for distance queries (docs/ARCHITECTURE.md, section 4). The solid
> // is read as the file states it: every face is its surface, trimmed by its own edge curves.
> // Nothing is repaired. What cannot be evaluated exactly is kept as a box, and a query near such a
> // box says that it does not know.
> //
> // A FaceSet never changes after it is built, and any number of threads may query it at once.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/kernel.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/sha256.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> struct FaceSetInfo {
>   std::uint32_t faces = 0;        // faces of the solid
>   std::uint32_t model_faces = 0;  // faces of the whole model: an answer's face number is below this
>   std::uint32_t exact = 0;        // evaluated
>   std::uint32_t freeform = 0;     // of those, the ones evaluated as patches (brep/patch.h)
>   std::uint32_t bound_only = 0;   // not evaluated: only a box that contains the face is known
>   std::uint32_t unbounded = 0;    // not even a box. Then no query of this solid has an answer
>   bool closed = false;            // every shell is closed, so inside and outside exist
>   // The surface was found to pass through itself, as that of a coil spring whose turns overlap. The
>   // solid is then read as one body: inside is where the surface goes around a point at least once.
>   bool crossing = false;
>   bool inside_out = false;  // the faces point into the material: read the other way round
>   double tolerance = 0.0;   // the largest gap measured in the solid, in mm
>   Box3 bounds;              // contains the whole surface. Infinite when a face has no box
>   // The content hash of everything the answers depend on: the geometry of the solid, the
>   // numbers of its faces and the tolerance. Not the names or where a file kept its entities.
>   // A FaceSet node of a graph names its solid by this.
>   Digest id{};
> };
>
> // How the sign of a result was found.
> enum class SignBy : std::uint8_t {
>   None,      // not found: the value spans both signs
>   Surface,   // the point is on the surface within the bound, so no sign is needed
>   Features,  // from the nearest face, edge or vertex
>   Rays,      // by counting crossings along a ray, because the nearest feature could not tell
>   Walk       // from another point with no surface between the two, because rays could not tell
> };
>
> struct FaceSetSample {
>   // With d the true signed distance to the solid: d >= value.lo() when lower_ok, and
>   // d <= value.hi() when upper_ok. Both are set unless a face that is not evaluated may be the
>   // nearest one, or the solid is not closed. Where the surface passes through itself one of them
>   // may be set alone: the nearest piece of the surface can lie inside the material, and the
>   // boundary is then farther away than that piece.
>   Interval value;
>   bool lower_ok = false;
>   bool upper_ok = false;
>   // A box that contains a point of the surface, a nearest one up to the width of `value`.
>   bool has_closest = false;
>   IVec3 closest;
>   double clear =
>       0.0;        // no surface is nearer than this, and neither is a face that is not evaluated
>   Vec3 gradient;  // unit vector: the direction in which the distance grows
>   std::uint32_t face = kNoIndex;  // the nearest face: an index into Model::faces
>   SignBy sign_by = SignBy::None;
>   // What the file's gaps add to both ends of `value` here, in mm: twice the largest gap of the
>   // faces that could be the nearest, and the rounding of frames (docs/specs/P2.md, section 14).
>   double gaps = 0.0;
> };
>
> struct FaceSetQuery {
>   bool hierarchy = true;  // false: test every face, for checking the hierarchy against
>   bool rays_only =
>       false;         // true: take the sign from rays alone, for checking the other rule against
>   bool walk = true;  // false: do not walk to another point for the sign
>   // false: widen `value` by the gaps of the whole solid, as every decision inside does, rather
>   // than by those that can matter at the point.
>   bool gaps_here = true;
> };
>
> // Which solids are searched for a surface that passes through itself (face_set.crossing).
> enum class OverlapCheck : std::uint8_t {
>   All,      // every solid (plans/P6.md, item 4)
>   Freeform  // only solids with a freeform face, the way before
> };
>
> struct FaceSetOptions {
>   OverlapCheck overlap = OverlapCheck::All;
> };
>
> class FaceSet {
>  public:
>   // Prepares solid number `solid` of the model. `tolerance` is the largest gap measured in it
>   // (brep::check), in mm. Reports what it cannot evaluate:
>   //   face_set.bound_only (warning): a face is kept as a box
>   //   face_set.unbounded (error): a face has no box either
>   //   face_set.open (error): the solid is not closed, so it has no inside
>   //   face_set.inside_out (warning): the solid is read the other way round
>   //   face_set.crossing (warning): the surface passes through itself, and the solid is read as
>   //     one body. Looked for in every solid, or only in those with freeform faces
>   //     (FaceSetOptions::overlap), at a fixed number of places on the faces and in the box: when
>   //     nothing is found, nothing is proven. Flat pieces that lie on top of each other count;
>   //     a solid that touches itself along a line (an edge it has there) does not
>   // Never returns null.
>   static std::shared_ptr<const FaceSet> build(const Model& model, std::uint32_t solid,
>                                               double tolerance, Diagnostics& diagnostics,
>                                               const FaceSetOptions& options = {});
>   // The same, with the gap of each edge and vertex the reader measured, so that a bound holds
>   // only the gaps that can matter where it is asked (docs/specs/P2.md, section 14). `check` is
>   // what brep::check gave for this model. A face gets the largest gap of its edges and vertices,
>   // and the solid's largest gap where one of them could not be measured. With the other form
>   // every face has `tolerance`.
>   static std::shared_ptr<const FaceSet> build(const Model& model, std::uint32_t solid,
>                                               const ModelCheck& check, Diagnostics& diagnostics,
>                                               const FaceSetOptions& options = {});
>   ~FaceSet();
>   FaceSet(const FaceSet&) = delete;
>   FaceSet& operator=(const FaceSet&) = delete;
>
>   const FaceSetInfo& info() const;
>   FaceSetSample eval(const Vec3& p, const FaceSetQuery& query = {}) const;
>   // No face that is not evaluated is nearer to p than this. Infinite when there is none.
>   double unevaluated(const Vec3& p) const;
>   // What the file's gaps add to both ends of a distance at p whose upper end, gaps left out, is
>   // `upper`: twice the largest gap of the faces that could be the nearest there, and the rounding
>   // of frames. Never more than what they add anywhere on the solid. A sample's `gaps`.
>   double gaps_near(const Vec3& p, double upper) const;
>   // The faces with a gap, as (Model::faces index, gap in mm), largest first.
>   std::vector<std::pair<std::uint32_t, double>> face_gaps() const;
>
>   // Is the surface point nearest to q inside the face? `face` is an index into Model::faces.
>   // Maybe: too close to the face's boundary to tell, or the face is not evaluated.
>   Tri in_trim(std::uint32_t face, const Vec3& q) const;
>   // Is p inside the solid, by counting crossings along rays alone? Maybe: no ray gave an answer.
>   // This does not use any face normal, and a ray that may meet a freeform face gives no answer,
>   // except where the surface passes through itself: there each crossing counts with its direction.
>   Tri inside_by_rays(const Vec3& p) const;
>
>   struct Data;
>   const Data& data() const { return *data_; }  // for the other files of src/brep
>
>  private:
>   FaceSet();
>   // `check`: null for one gap on every face.
>   static std::shared_ptr<const FaceSet> build_with(const Model& model, std::uint32_t solid,
>                                                    double tolerance, const ModelCheck* check,
>                                                    Diagnostics& diagnostics,
>                                                    const FaceSetOptions& options);
>   void on_crossing_surface(const Vec3& p, double off, const FaceSetQuery& query,
>                            FaceSetSample& out) const;
>   std::unique_ptr<Data> data_;
> };
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[F3 a solid names itself by a content id, the SHA-256 of a canonical dump of everything its answers depend on]] - `rationale_for` [INFERRED]
- [[FaceSet_1]] - `contains` [EXTRACTED]
- [[FaceSetInfo]] - `contains` [EXTRACTED]
- [[FaceSetOptions]] - `contains` [EXTRACTED]
- [[FaceSetQuery]] - `contains` [EXTRACTED]
- [[FaceSetSample]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Model_16]] - `imports` [EXTRACTED]
- [[OverlapCheck]] - `contains` [EXTRACTED]
- [[SignBy]] - `contains` [EXTRACTED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[brepcurvature.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[bricks_test.cpp]] - `imports` [EXTRACTED]
- [[census.cpp]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[compile.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curve_edges_test.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[face_set.cpp]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[face_set_test.cpp]] - `imports` [EXTRACTED]
- [[featurecheck.cpp]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[fingerprint_test.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `imports` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[patch_test.cpp]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[recognise_test.cpp]] - `imports` [EXTRACTED]
- [[reference.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[service.h]] - `imports` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[shell_test.cpp]] - `imports` [EXTRACTED]
- [[simulator.cpp]] - `imports` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225