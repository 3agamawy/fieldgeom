---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:98](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:98)

```cpp
class FaceSet {
 public:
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
  // The same, with the gap of each edge and vertex the reader measured, so that a bound holds
  // only the gaps that can matter where it is asked (docs/specs/P2.md, section 14). `check` is
  // what brep::check gave for this model. A face gets the largest gap of its edges and vertices,
  // and the solid's largest gap where one of them could not be measured. With the other form
  // every face has `tolerance`.
  static std::shared_ptr<const FaceSet> build(const Model& model, std::uint32_t solid,
                                              const ModelCheck& check, Diagnostics& diagnostics,
                                              const FaceSetOptions& options = {});
  ~FaceSet();
  FaceSet(const FaceSet&) = delete;
  FaceSet& operator=(const FaceSet&) = delete;

  const FaceSetInfo& info() const;
  FaceSetSample eval(const Vec3& p, const FaceSetQuery& query = {}) const;
  // No face that is not evaluated is nearer to p than this. Infinite when there is none.
  double unevaluated(const Vec3& p) const;
  // What the file's gaps add to both ends of a distance at p whose upper end, gaps left out, is
  // `upper`: twice the largest gap of the faces that could be the nearest there, and the rounding
  // of frames. Never more than what they add anywhere on the solid. A sample's `gaps`.
  double gaps_near(const Vec3& p, double upper) const;
  // The faces with a gap, as (Model::faces index, gap in mm), largest first.
  std::vector<std::pair<std::uint32_t, double>> face_gaps() const;

  // Is the surface point nearest to q inside the face? `face` is an index into Model::faces.
  // Maybe: too close to the face's boundary to tell, or the face is not evaluated.
  Tri in_trim(std::uint32_t face, const Vec3& q) const;
  // Is p inside the solid, by counting crossings along rays alone? Maybe: no ray gave an answer.
  // This does not use any face normal, and a ray that may meet a freeform face gives no answer,
  // except where the surface passes through itself: there each crossing counts with its direction.
  Tri inside_by_rays(const Vec3& p) const;

  struct Data;
  const Data& data() const { return *data_; }  // for the other files of src/brep

 private:
  FaceSet();
  // `check`: null for one gap on every face.
  static std::shared_ptr<const FaceSet> build_with(const Model& model, std::uint32_t solid,
                                                   double tolerance, const ModelCheck* check,
                                                   Diagnostics& diagnostics,
                                                   const FaceSetOptions& options);
  void on_crossing_surface(const Vec3& p, double off, const FaceSetQuery& query,
                           FaceSetSample& out) const;
  std::unique_ptr<Data> data_;
};
```
<!-- context:end -->

## Connections
- [[dot-FaceSet()]] - `method` [EXTRACTED]
- [[dot-Reader()_1]] - `references` [INFERRED]
- [[dot-build()]] - `method` [EXTRACTED]
- [[dot-build_with()]] - `method` [EXTRACTED]
- [[dot-data()_1]] - `method` [EXTRACTED]
- [[dot-eval()_2]] - `method` [EXTRACTED]
- [[dot-face_gaps()]] - `method` [EXTRACTED]
- [[dot-face_set()]] - `references` [INFERRED]
- [[dot-finish()_2]] - `references` [INFERRED]
- [[dot-gaps_near()]] - `method` [EXTRACTED]
- [[dot-hold_against_the_formula()]] - `references` [INFERRED]
- [[dot-in_trim()]] - `method` [EXTRACTED]
- [[dot-info()]] - `method` [EXTRACTED]
- [[dot-inside_by_rays()]] - `method` [EXTRACTED]
- [[dot-on_crossing_surface()]] - `method` [EXTRACTED]
- [[dot-operator=()_3]] - `method` [EXTRACTED]
- [[dot-solids()]] - `references` [INFERRED]
- [[dot-unevaluated()]] - `method` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Documentedit()]] - `references` [INFERRED]
- [[FaceSetbuild_with()]] - `references` [INFERRED]
- [[FaceSeteval()]] - `method` [EXTRACTED]
- [[FaceSetface_gaps()]] - `method` [EXTRACTED]
- [[FaceSetgaps_near()]] - `method` [EXTRACTED]
- [[FaceSetin_trim()]] - `method` [EXTRACTED]
- [[FaceSetinfo()]] - `method` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `method` [EXTRACTED]
- [[FaceSeton_crossing_surface()]] - `method` [EXTRACTED]
- [[FaceSetunevaluated()]] - `method` [EXTRACTED]
- [[agrees_with_its_formula()]] - `references` [INFERRED]
- [[check()_1]] - `references` [INFERRED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[make_runs()]] - `references` [INFERRED]
- [[measure()_1]] - `references` [INFERRED]
- [[passes()]] - `references` [INFERRED]
- [[points_around()]] - `references` [INFERRED]
- [[run()_8]] - `references` [INFERRED]
- [[unique_ptr_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17