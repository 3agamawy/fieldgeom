---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 116"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# PatchFace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:106](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:106)

```cpp
class PatchFace {
 public:
  // Prepares a face. `sense` is +1 when the face's normal is its surface's, and -1 otherwise.
  // `runs` holds the boundary without the edges that the face uses twice. Returns nullptr, or
  // the reason as words that finish the sentence "its boundary ...".
  const char* build(PatchSurface surface, double sense, std::span<const BoundaryRun> runs,
                    double tolerance);

  const PatchSurface& surface() const { return surface_; }
  // A box around the face.
  const Box3& box() const { return box_; }
  // Boxes that together hold the face, at most `most` of them.
  std::vector<Box3> boxes(std::size_t most) const;
  std::size_t leaves() const { return leaves_.size(); }
  // The middle of a leaf and the surface's normal there. False when that is not inside the face.
  bool middle(std::size_t leaf, Vec3& at, Vec3& normal) const;

  // `limit`: a distance to the face that is known already, say from its edges.
  PatchFoot nearest(const Vec3& p, double limit) const;
  // The nearest point of the surface where it is next to the face, inside the face or not.
  PatchFoot nearest_untrimmed(const Vec3& p) const;
  // Every place where the ray p + t way, t > 0, passes through the surface next to the face. False:
  // not certain, because the ray touches the surface, starts on it, or comes within `margin` of a
  // side of one of the leaves. `way` has length 1.
  bool crossings(const Vec3& p, const Vec3& way, double margin,
                 std::vector<PatchCrossing>& out) const;
  // Is the surface's point at (u, v) inside the face? Maybe: too close to the boundary to tell.
  Tri inside(double u, double v) const;
  // The surface's normal next to a point of the face or of its boundary, with everything it may
  // be when that point is only known to within `off`. False when there is none.
  bool normal_near(const Vec3& x, double off, IVec3& normal) const;

 private:
  struct Leaf {
    std::uint32_t first = 0;  // its control points, in points_
    double u0 = 0.0, u1 = 0.0, v0 = 0.0, v1 = 0.0;
    bool cut = true;  // the face's boundary passes through it
    Box3 box;
  };
  // A straight piece of the boundary in the plane of the parameters, the face on its left.
  struct Side {
    double a[2];
    double b[2];
    double band = 0.0;  // the true boundary is within this of it
    std::uint32_t before = kNoIndex;
    std::uint32_t after = kNoIndex;
  };
  struct Node {
    Box3 box;
    std::uint32_t child[2] = {kNoIndex, kNoIndex};
    std::uint32_t first = 0;
    std::uint32_t count = 0;
  };
  struct Node2 {
    double lo[2];
    double hi[2];
    double band = 0.0;  // the widest of the sides below it
    std::uint32_t child[2] = {kNoIndex, kNoIndex};
    std::uint32_t first = 0;
    std::uint32_t count = 0;
  };
  friend class PatchExport;
  friend class PatchRay;
  friend class PatchSolver;
  friend class PatchTracer;

  void cut_into_leaves();
  void grow(std::uint32_t first, std::uint32_t count);
  void grow_sides(std::uint32_t first, std::uint32_t count);
  // Does the boundary pass through this part of the parameters?
  bool meets(double u0, double u1, double v0, double v1) const;
  void finish();

  PatchSurface surface_;
  double scale_[2] = {1.0, 1.0};  // a step in u or v times this is about as long as on the surface
  std::vector<Leaf> leaves_;
  std::vector<Control> points_;
  std::vector<Node> nodes_;
  std::vector<Side> sides_;
  std::vector<Node2> side_nodes_;
```
*… 6 more lines: [include/fieldgeom/brep/patch.h:106-191](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:106)*
<!-- context:end -->

## Connections
- [[dot-PatchExport()]] - `references` [EXTRACTED]
- [[dot-PatchRay()]] - `references` [EXTRACTED]
- [[dot-PatchSolver()]] - `references` [EXTRACTED]
- [[dot-PatchTracer()]] - `references` [EXTRACTED]
- [[dot-add()_16]] - `references` [EXTRACTED]
- [[dot-box()_4]] - `method` [EXTRACTED]
- [[dot-boxes()]] - `method` [EXTRACTED]
- [[dot-build()_1]] - `method` [EXTRACTED]
- [[dot-crossings()]] - `method` [EXTRACTED]
- [[dot-cut()_1]] - `references` [EXTRACTED]
- [[dot-cut()_2]] - `references` [INFERRED]
- [[dot-cut_into_leaves()]] - `method` [EXTRACTED]
- [[dot-finish()_1]] - `method` [EXTRACTED]
- [[dot-follow()_1]] - `references` [INFERRED]
- [[dot-grow()]] - `method` [EXTRACTED]
- [[dot-grow_sides()]] - `method` [EXTRACTED]
- [[dot-inside()]] - `method` [EXTRACTED]
- [[dot-leaf()_4]] - `references` [INFERRED]
- [[dot-leaf()_3]] - `references` [INFERRED]
- [[dot-leaves()]] - `method` [EXTRACTED]
- [[dot-meets()]] - `method` [EXTRACTED]
- [[dot-middle()]] - `method` [EXTRACTED]
- [[dot-nearest()]] - `method` [EXTRACTED]
- [[dot-nearest_untrimmed()]] - `method` [EXTRACTED]
- [[dot-normal_near()]] - `method` [EXTRACTED]
- [[dot-part()]] - `references` [EXTRACTED]
- [[dot-place()_2]] - `references` [EXTRACTED]
- [[dot-settle()_1]] - `references` [INFERRED]
- [[dot-surface()_5]] - `method` [EXTRACTED]
- [[dot-walk()_2]] - `references` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[CrossingSearch]] - `references` [EXTRACTED]
- [[FaceSetin_trim()]] - `references` [INFERRED]
- [[FaceSurface]] - `references` [EXTRACTED]
- [[Leaf_1]] - `contains` [EXTRACTED]
- [[Node_3]] - `contains` [EXTRACTED]
- [[Node2]] - `contains` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[PatchExport]] - `references` [EXTRACTED]
- [[PatchFaceboxes()]] - `method` [EXTRACTED]
- [[PatchFacebuild()]] - `method` [EXTRACTED]
- [[PatchFacecrossings()]] - `method` [EXTRACTED]
- [[PatchFacecut_into_leaves()]] - `method` [EXTRACTED]
- [[PatchFacefinish()]] - `method` [EXTRACTED]
- [[PatchFacegrow()]] - `method` [EXTRACTED]
- [[PatchFacegrow_sides()]] - `method` [EXTRACTED]
- [[PatchFaceinside()]] - `method` [EXTRACTED]
- [[PatchFacemeets()]] - `method` [EXTRACTED]
- [[PatchFacemiddle()]] - `method` [EXTRACTED]
- [[PatchFacenearest()]] - `method` [EXTRACTED]
- [[PatchFacenearest_untrimmed()]] - `method` [EXTRACTED]
- [[PatchFacenormal_near()]] - `method` [EXTRACTED]
- [[PatchRay]] - `references` [EXTRACTED]
- [[PatchSolver]] - `references` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[PatchTracer]] - `references` [EXTRACTED]
- [[Side_1]] - `contains` [EXTRACTED]
- [[check()]] - `references` [INFERRED]
- [[curvature()_1]] - `references` [INFERRED]
- [[cut_into_pieces()]] - `references` [EXTRACTED]
- [[ends_]] - `defines` [EXTRACTED]
- [[face_normal()]] - `references` [INFERRED]
- [[follow_ray()]] - `references` [INFERRED]
- [[foot_on()_1]] - `references` [INFERRED]
- [[hit_face()]] - `references` [INFERRED]
- [[measure()_1]] - `references` [EXTRACTED]
- [[nearest()_3]] - `references` [EXTRACTED]
- [[nodes_]] - `defines` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[points_]] - `defines` [EXTRACTED]
- [[reach_]] - `defines` [EXTRACTED]
- [[scale_]] - `defines` [EXTRACTED]
- [[side_nodes_]] - `defines` [EXTRACTED]
- [[side_order_]] - `defines` [EXTRACTED]
- [[sides_]] - `defines` [EXTRACTED]
- [[uint32_t_114]] - `references` [EXTRACTED]
- [[uint8_t_3]] - `references` [EXTRACTED]
- [[vector_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116