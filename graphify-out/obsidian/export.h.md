---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# export.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/mesh/export.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h) · 143 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A mesh for export and for utilities, with its sharp edges where the faces meet
// (docs/specs/PHASE_1_5.md, step #12), and the creases of a shape (step #10). It stands beside
// the display mesh of surface.h and replaces nothing of it.
//
// The mesh is made on a grid. The field gives the sign at every grid point next to the surface
// and the place where the surface crosses each grid line between two signs, with the record of
// the face it crosses. A cell gets one corner:
//
//   one record among its crossings:  a point of that face;
//   two records:                      a point on the line where the two faces meet;
//   three or more:                    the point where they meet.
//
// Which case it is comes from the records alone. No angle between normals decides where an edge
// is: a tight fillet (one record) gets none, and two records that meet at 5 degrees get one. The
// line and the point are found on the faces' own surfaces (query/curvature.h, face_geometry):
// each step moves the corner onto the tangent planes of the faces at their places next to it,
// until it no longer moves. A face without a surface of its own (a turned or swept piece) gives
// the tangent planes of its crossings instead, once, and the corner says that it was not refined.
//
// One corner a cell: a wall thinner than a cell cannot be shown, as in every mesh of this kind.
// Such cells are counted in `thin`.
```

> [!abstract]- Full source (143 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A mesh for export and for utilities, with its sharp edges where the faces meet
> // (docs/specs/PHASE_1_5.md, step #12), and the creases of a shape (step #10). It stands beside
> // the display mesh of surface.h and replaces nothing of it.
> //
> // The mesh is made on a grid. The field gives the sign at every grid point next to the surface
> // and the place where the surface crosses each grid line between two signs, with the record of
> // the face it crosses. A cell gets one corner:
> //
> //   one record among its crossings:  a point of that face;
> //   two records:                      a point on the line where the two faces meet;
> //   three or more:                    the point where they meet.
> //
> // Which case it is comes from the records alone. No angle between normals decides where an edge
> // is: a tight fillet (one record) gets none, and two records that meet at 5 degrees get one. The
> // line and the point are found on the faces' own surfaces (query/curvature.h, face_geometry):
> // each step moves the corner onto the tangent planes of the faces at their places next to it,
> // until it no longer moves. A face without a surface of its own (a turned or swept piece) gives
> // the tangent planes of its crossings instead, once, and the corner says that it was not refined.
> //
> // One corner a cell: a wall thinner than a cell cannot be shown, as in every mesh of this kind.
> // Such cells are counted in `thin`.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::mesh {
>
> struct ExportOptions {
>   double cell = 0.0;       // the side of a cell, mm. 0: the longest side of the shape's box / 96
>   double within_mm = 0.0;  // above 0: the field may be asked with this allowance (the GPU)
>   std::uint64_t most = 4'000'000;  // cells. A grid that would hold more is not made
> };
>
> // A corner that lies where two faces meet.
> struct EdgePoint {
>   std::uint32_t point = 0;  // index into ExportMesh::points
>   PatchId a;
>   PatchId b;
>   Vec3 normal_a;  // of length 1, out of the material, of face a at the point
>   Vec3 normal_b;
> };
>
> struct ExportMesh {
>   double cell = 0.0;
>   std::vector<Vec3> points;
>   std::vector<std::uint32_t> triangles;  // three corners each, counter-clockwise seen from outside
>   std::vector<PatchId> records;          // one per triangle: the face it belongs to
>   // One per point. How many records met in its cell: 1 a face, 2 an edge, 3 or more a corner.
>   std::vector<std::uint8_t> meets;
>   // One per point. 1: the point lies on the own surface of every face it belongs to. 0: it was
>   // placed from the tangent planes of the crossings alone, or was held inside its cell.
>   std::vector<std::uint8_t> refined;
>   std::vector<EdgePoint> edges;  // the points with two records
>
>   std::uint64_t on_faces = 0;
>   std::uint64_t on_edges = 0;
>   std::uint64_t on_corners = 0;
>   std::uint64_t not_refined = 0;
>   std::uint64_t thin = 0;       // cells where two sheets of the surface pass
>   std::uint64_t uncertain = 0;  // grid points whose sign the field could not prove
>   std::uint64_t asked = 0;      // points the field was asked about
>   std::string note;             // no mesh: why
> };
>
> // Cancelled through `job`, it returns a mesh without triangles and says so in `note`.
> ExportMesh export_mesh(const compile::Program& program, const eval::Evaluator& evaluator,
>                        const ExportOptions& options, JobContext& job);
>
> // Sides of triangles that are not shared by exactly two triangles. 0: the mesh is closed.
> std::uint64_t open_sides(const ExportMesh& mesh);
>
> // A binary STL. STL has no room for a 64-bit record: records_text() gives them, to write beside.
> std::string stl_bytes(const ExportMesh& mesh);
> // One line a triangle: the record of its face as 16 hexadecimal digits.
> std::string records_text(const ExportMesh& mesh);
>
> // ------------------------------------------------------------------------------------- creases
> enum class CreaseKind : std::uint8_t {
>   Smooth,   // the two faces have the same normal there: no crease, only a change of record
>   Convex,   // an outside edge: the material is the narrow side
>   Concave,  // an inside edge: the air is the narrow side. A tool leaves a round here
>   Mixed     // of a whole edge: its points are not all of one kind
> };
> constexpr const char* to_string(CreaseKind k) {
>   switch (k) {
>     case CreaseKind::Smooth:
>       return "smooth";
>     case CreaseKind::Convex:
>       return "convex";
>     case CreaseKind::Concave:
>       return "concave";
>     case CreaseKind::Mixed:
>       return "mixed";
>   }
>   return "?";
> }
>
> struct CreasePoint {
>   Vec3 point;
>   PatchId a;
>   PatchId b;
>   double angle = 0.0;  // degrees between the two outward normals: 0 smooth, 90 a square edge
>   CreaseKind kind = CreaseKind::Smooth;
>   Vec3 along;  // of length 1: the direction of the edge there (zero where the faces are smooth)
> };
>
> // Every pair of faces that meet, with what was found along their edge.
> struct Crease {
>   PatchId a;  // a.bits < b.bits
>   PatchId b;
>   CreaseKind kind = CreaseKind::Smooth;
>   double least_angle = 0.0;  // degrees
>   double most_angle = 0.0;
>   std::uint32_t points = 0;
>   Vec3 at;  // one of its points
> };
>
> struct Creases {
>   std::vector<CreasePoint> points;
>   std::vector<Crease> edges;  // sorted by the records' bits
>   std::uint64_t asked = 0;
> };
>
> // Two normals closer than this many degrees count as the same: the faces meet smoothly.
> inline constexpr double kSmoothDegrees = 1e-3;
>
> // From the edge points of a mesh. Whether an edge is convex or concave is asked of the field: a
> // point just beside the edge, along the difference of the two normals, is outside the material
> // at a convex edge and inside it at a concave one.
> Creases creases(const compile::Program& program, const eval::Evaluator& evaluator,
>                 const ExportMesh& mesh);
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[Crease]] - `contains` [EXTRACTED]
- [[CreaseKind]] - `contains` [EXTRACTED]
- [[CreasePoint]] - `contains` [EXTRACTED]
- [[Creases]] - `contains` [EXTRACTED]
- [[EdgePoint]] - `contains` [EXTRACTED]
- [[ExportMesh]] - `contains` [EXTRACTED]
- [[ExportOptions]] - `contains` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[dfm.h]] - `imports` [EXTRACTED]
- [[dfm_test.cpp]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.cpp]] - `imports` [EXTRACTED]
- [[export_test.cpp]] - `imports` [EXTRACTED]
- [[fgchecks.cpp]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[scan_test.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[to_string()_6]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185