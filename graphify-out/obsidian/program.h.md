---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# program.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/compile/program.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h) · 175 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part
- 2026-12-05 · `f6b0b014f` · compile: the graph becomes leaves and a tape

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A program: a field graph lowered to a flat list of leaves and a short tape of min, max, negate
// and offset instructions over them (docs/ARCHITECTURE.md, section 5). Every transform above a
// leaf is folded into the leaf, so evaluation never walks a transform stack. A program is
// immutable: an edit of the graph compiles a new one.
```

> [!abstract]- Full source (175 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A program: a field graph lowered to a flat list of leaves and a short tape of min, max, negate
> // and offset instructions over them (docs/ARCHITECTURE.md, section 5). Every transform above a
> // leaf is folded into the leaf, so evaluation never walks a transform stack. A program is
> // immutable: an edit of the graph compiles a new one.
> #pragma once
>
> #include <cstdint>
> #include <functional>
> #include <memory>
> #include <span>
> #include <vector>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/distance_class.h"
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/prim/primitive.h"
> #include "fieldgeom/sweep/sweep.h"
>
> namespace fg::brep {
> class FaceSet;
> }
>
> namespace fg::compile {
>
> enum class LeafKind : std::uint8_t {
>   Plane,
>   Sphere,
>   Box,
>   Cylinder,
>   Capsule,
>   Cone,
>   Torus,
>   Revolve,
>   FaceSet,
>   Sweep
> };
>
> // How a leaf sits in the world. The map from world coordinates to the leaf's own frame is the
> // composition of every Transform and Scale node above it, each taken exactly as its numbers state
> // it. The composition is carried as intervals, so `to_local` contains that exact map. A frame
> // whose axes are not perfectly perpendicular shears the leaf by about 1e-16 of its size: that is
> // the shape the numbers describe, and `stretch` and `back` bound what it does to distances.
> struct Placement {
>   bool identity = true;   // no transform above the leaf: the two frames are the same
>   IAffine to_local;       // world -> the leaf's own frame
>   Interval stretch{1.0};  // a world distance is an own-frame distance times a factor in here
>   double g = 1.0;         // transpose(M) * M = g * (I + E), M the matrix of to_local, and
>   double back = 0.0;      // the norm of E * inverse(I + E) is at most this
> };
>
> // The piece of a design that a face comes from: its node, the node's face and its placement.
> struct FaceFrom {
>   graph::NodeId source;
>   std::uint32_t face = 0;
>   std::uint32_t instance = 0;
> };
>
> struct Leaf {
>   LeafKind kind = LeafKind::Sphere;
>   Placement place;
>   prim::Params params{};       // primitives: the sizes, in the leaf's own frame
>   std::uint32_t resource = 0;  // FaceSet: index into Program::face_sets. Sweep: into sweeps
>   graph::NodeId source;        // the node this leaf came from, for identity
>   std::uint32_t instance = 0;  // index into Program::instances
>   Box3 bounds;                 // a world box that contains the leaf's surface
>   // A solid that was worked out from a design (fieldgeom/boundary): where each face comes from.
>   std::shared_ptr<const std::vector<FaceFrom>> from;
> };
> // A Sweep leaf numbers its faces by the move and by the stage of the tool that the answer comes
> // from: face = stage * kSweepMoves + move. A face number has 32 bits, so a tool may have
> // kSweepStages stages at most. compile() refuses a sweep with more moves or more stages.
> inline constexpr std::uint32_t kSweepMoves = std::uint32_t{1} << PatchId::kOpBits;
> inline constexpr std::uint32_t kSweepStages = std::uint32_t{1} << (32 - PatchId::kOpBits);
>
> // What face number `face` of the leaf is called in a result.
> inline FaceFrom named(const Leaf& leaf, std::uint32_t face) {
>   if (leaf.from != nullptr && face < leaf.from->size()) return (*leaf.from)[face];
>   return {leaf.source, face, leaf.instance};
> }
> // The record that a result carries for face number `face` of the leaf (fieldgeom/core/patch_id.h).
> // THE one place where a record is formed. A face of an imported solid is an ImportedFace. A face
> // of a shape designed here is a PrimitiveFace, also where the design was worked out into a solid
> // first (`from`). compile() has refused whatever does not fit the record, so nothing is cut off
> // here. A leaf that names no face (far from every face of an imported solid) gives kNoFace.
> inline PatchId patch_of(const Leaf& leaf, std::uint32_t face) {
>   // A surface that a move of a tool made: the move, the stage of the tool, and which sweep of the
>   // program it is. The zone of the tool is the role of that stage (sweep::Stage::role).
>   if (leaf.kind == LeafKind::Sweep) {
>     return PatchId(SurfaceRole::SweptCut, face % kSweepMoves, face / kSweepMoves, leaf.resource);
>   }
>   const bool designed =
>       leaf.kind != LeafKind::FaceSet || (leaf.from != nullptr && face < leaf.from->size());
>   const FaceFrom from = named(leaf, face);
>   return PatchId(designed ? SurfaceRole::PrimitiveFace : SurfaceRole::ImportedFace, from.source.v,
>                  from.face >= PatchId::kNoFace ? PatchId::kNoFace : from.face, from.instance);
> }
>
> // Operands a and b are the positions of earlier instructions, except for Leaf, where a is the
> // position of the leaf. Offset subtracts c, which is the node's distance in world millimetres
> // (an interval, because a scale above the node multiplies it).
> enum class Op : std::uint8_t { Leaf, Min, Max, Neg, Offset, MinRange, MaxRange };
> struct Instr {
>   Op op = Op::Leaf;
>   std::uint32_t a = 0;
>   std::uint32_t b = 0;
>   Interval c{0.0};
> };
>
> // One placement of a sub-shape: the Transform and Scale nodes above it, outermost first. Leaves
> // below the same nodes share an entry. Entry 0 is "placed nowhere": no transform above.
> struct InstanceInfo {
>   std::vector<graph::NodeId> path;
>   friend bool operator==(const InstanceInfo&, const InstanceInfo&) = default;
> };
>
> struct Program {
>   std::vector<Leaf> leaves;
>   std::vector<Instr> tape;  // postfix order: the last instruction is the root
>   std::vector<std::shared_ptr<const brep::FaceSet>> face_sets;
>   std::vector<std::shared_ptr<const sweep::Swept>> sweeps;  // by Leaf::resource of a Sweep leaf
>   std::vector<InstanceInfo> instances;
>   DistanceClass root_class;
>   Box3 bounds;  // a world box that contains the whole shape, infinite when it has no end
> };
>
> // The whole leaf interface. Every kind of leaf answers through these two functions.
> //
> // `value` is the leaf's field at the point. When lower_ok, the true signed distance to the leaf's
> // shape is at least value.lo(); when upper_ok, it is at most value.hi(). A primitive sets both,
> // so its value contains the true distance. `closest`, when has_closest, is a world box that
> // contains a point lying exactly on the leaf's surface, a nearest one up to rounding.
> struct LeafSample {
>   Interval value;
>   bool lower_ok = true;
>   bool upper_ok = true;
>   IVec3 closest;
>   bool has_closest = true;
>   Vec3 gradient;  // unit vector in world axes
>   std::uint32_t face = 0;
> };
> // The same promises for every point of a box.
> struct LeafRange {
>   Interval value;
>   bool lower_ok = true;
>   bool upper_ok = true;
> };
> LeafSample leaf_eval(const Program& program, std::uint32_t leaf, const Vec3& p);
> LeafRange leaf_range(const Program& program, std::uint32_t leaf, const IVec3& box);
>
> // Where the imported solids come from: the blob a FaceSet node names by its content hash.
> using Resources = std::function<std::shared_ptr<const brep::FaceSet>(const graph::ResourceId&)>;
> // The same for the swept solids that Sweep nodes name.
> using Sweeps = std::function<std::shared_ptr<const sweep::Swept>(const graph::ResourceId&)>;
>
> struct Compiled {
>   std::shared_ptr<const Program> program;  // null when there are errors
>   std::vector<Diagnostic> diagnostics;
> };
> // Lowers the graph under `root`, with the parameter values the graph holds now. Reports what
> // validate reports, and also sizes that describe no shape and frames that are not rigid.
> //
> // `placements`: the placement table of an earlier compile of the same model
> // (Program::instances). Its paths keep their numbers and new paths follow them, so the record of
> // a face that an edit did not touch stays the same bit for bit, in every placement of an
> // assembly. Empty: numbered from nothing, in the order the graph is walked.
> Compiled compile(const graph::Graph& graph, graph::NodeId root, const Resources& resources = {},
>                  std::span<const InstanceInfo> placements = {}, const Sweeps& sweeps = {});
>
> }  // namespace fg::compile
> ```
<!-- context:end -->

## Connections
- [[Compiled]] - `contains` [EXTRACTED]
- [[FaceFrom]] - `contains` [EXTRACTED]
- [[FaceSet]] - `contains` [EXTRACTED]
- [[InstanceInfo]] - `contains` [EXTRACTED]
- [[Instr]] - `contains` [EXTRACTED]
- [[Leaf]] - `contains` [EXTRACTED]
- [[LeafKind]] - `contains` [EXTRACTED]
- [[LeafRange]] - `contains` [EXTRACTED]
- [[LeafSample]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Op_1]] - `contains` [EXTRACTED]
- [[Placement]] - `contains` [EXTRACTED]
- [[Program]] - `contains` [EXTRACTED]
- [[Resources]] - `contains` [EXTRACTED]
- [[Sweeps_1]] - `contains` [EXTRACTED]
- [[assembly_test.cpp]] - `imports` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[compile.cpp]] - `imports` [EXTRACTED]
- [[compileformula.h]] - `imports` [EXTRACTED]
- [[compile_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curvature_test.cpp]] - `imports` [EXTRACTED]
- [[curve_edges_test.cpp]] - `imports` [EXTRACTED]
- [[dfm.h]] - `imports` [EXTRACTED]
- [[dfm_test.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[distance_class.h]] - `imports` [EXTRACTED]
- [[document.cpp]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[elements.h]] - `imports` [EXTRACTED]
- [[eval_test.cpp]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[export_test.cpp]] - `imports` [EXTRACTED]
- [[face.cpp]] - `imports` [EXTRACTED]
- [[face_set_test.cpp]] - `imports` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `imports` [EXTRACTED]
- [[featurecheck.h]] - `imports` [EXTRACTED]
- [[feature_test.cpp]] - `imports` [EXTRACTED]
- [[field_apart_test.cpp]] - `imports` [EXTRACTED]
- [[frames.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gpu_evaluator.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[named()]] - `contains` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[patch_id_test.cpp]] - `imports` [EXTRACTED]
- [[patch_of()]] - `contains` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[scan_test.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `imports` [EXTRACTED]
- [[shape_test.cpp]] - `imports` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[spans.h]] - `imports` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[stock_test.cpp]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[sweep_test.cpp]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view_test.cpp]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185