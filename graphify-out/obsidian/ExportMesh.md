---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 328"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_328
---

# ExportMesh

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::ExportMesh` · in [[export.h]] · [include/fieldgeom/mesh/export.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:53)

```cpp
struct ExportMesh {
  double cell = 0.0;
  std::vector<Vec3> points;
  std::vector<std::uint32_t> triangles;  // three corners each, counter-clockwise seen from outside
  std::vector<PatchId> records;          // one per triangle: the face it belongs to
  // One per point. How many records met in its cell: 1 a face, 2 an edge, 3 or more a corner.
  std::vector<std::uint8_t> meets;
  // One per point. 1: the point lies on the own surface of every face it belongs to. 0: it was
  // placed from the tangent planes of the crossings alone, or was held inside its cell.
  std::vector<std::uint8_t> refined;
  std::vector<EdgePoint> edges;  // the points with two records

  std::uint64_t on_faces = 0;
  std::uint64_t on_edges = 0;
  std::uint64_t on_corners = 0;
  std::uint64_t not_refined = 0;
  std::uint64_t thin = 0;       // cells where two sheets of the surface pass
  std::uint64_t uncertain = 0;  // grid points whose sign the field could not prove
  std::uint64_t asked = 0;      // points the field was asked about
  std::string note;             // no mesh: why
};
```
<!-- context:end -->

## Connections
- [[dot-mesh()_1]] - `references` [EXTRACTED]
- [[EdgePoint]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[TEST()_22]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[asked_9]] - `defines` [EXTRACTED]
- [[cell_10]] - `defines` [EXTRACTED]
- [[creases()]] - `references` [EXTRACTED]
- [[edges_6]] - `defines` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]
- [[export_mesh()]] - `references` [EXTRACTED]
- [[meets_1]] - `defines` [EXTRACTED]
- [[not_refined]] - `defines` [EXTRACTED]
- [[note_5]] - `defines` [EXTRACTED]
- [[on_corners]] - `defines` [EXTRACTED]
- [[on_edges]] - `defines` [EXTRACTED]
- [[on_faces]] - `defines` [EXTRACTED]
- [[open_sides()]] - `references` [EXTRACTED]
- [[points_20]] - `defines` [EXTRACTED]
- [[records_1]] - `defines` [EXTRACTED]
- [[records_text()]] - `references` [EXTRACTED]
- [[refined]] - `defines` [EXTRACTED]
- [[stl_bytes()]] - `references` [EXTRACTED]
- [[string_93]] - `references` [EXTRACTED]
- [[thin]] - `defines` [EXTRACTED]
- [[triangles_3]] - `defines` [EXTRACTED]
- [[uint32_t_90]] - `references` [EXTRACTED]
- [[uint64_t_52]] - `references` [EXTRACTED]
- [[uint8_t_12]] - `references` [EXTRACTED]
- [[uncertain]] - `defines` [EXTRACTED]
- [[vector_119]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_328