---
source_file: "include/fieldgeom/step/reader.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# reader.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/step/reader.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/reader.h) · 36 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-03 · `cfddbe112` · P1: reformat the list of diagnostic codes in the reader header
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The STEP importer: ISO 10303-21 files written to AP203, AP214 or AP242. Read-only and our own
// code. It reads solids bounded by planes, cylinders, cones, spheres, tori, B-spline surfaces and
// surfaces of revolution and of linear extrusion, with edges that are lines, conics and B-spline
// curves, the units of each shape, and the assembly structure. Everything else in a file is
// counted and reported: see io::ImportResult.
//
// Diagnostic codes of this layer, besides those of the exchange-file layer (step/part21.h) and
// of the checks (brep/check.h):
//   step.dangling_reference, step.invalid_instance, step.invalid_geometry, step.unexpected_type,
//   step.unusable, step.incomplete_face                          a solid lost something (errors)
//   step.deferred_curve, step.deferred_surface, step.unsupported_curve, step.unsupported_surface,
//   step.unsupported_loop, step.unsupported_content, step.unsupported_placement,
//   step.unsupported_unit                                        recognized and not read
//   step.unknown_type, step.unknown_schema, step.deferred_content   not known, or not needed
//   step.no_units, step.mixed_units, step.edge_direction, step.coincident_vertices,
//   step.edge_curve_not_closed, step.shared_solid, step.placement_order,
//   step.occurrence_without_placement, step.assembly_cycle, step.no_product_structure,
//   step.solid_without_representation, step.limit
```

> [!abstract]- Full source (36 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The STEP importer: ISO 10303-21 files written to AP203, AP214 or AP242. Read-only and our own
> // code. It reads solids bounded by planes, cylinders, cones, spheres, tori, B-spline surfaces and
> // surfaces of revolution and of linear extrusion, with edges that are lines, conics and B-spline
> // curves, the units of each shape, and the assembly structure. Everything else in a file is
> // counted and reported: see io::ImportResult.
> //
> // Diagnostic codes of this layer, besides those of the exchange-file layer (step/part21.h) and
> // of the checks (brep/check.h):
> //   step.dangling_reference, step.invalid_instance, step.invalid_geometry, step.unexpected_type,
> //   step.unusable, step.incomplete_face                          a solid lost something (errors)
> //   step.deferred_curve, step.deferred_surface, step.unsupported_curve, step.unsupported_surface,
> //   step.unsupported_loop, step.unsupported_content, step.unsupported_placement,
> //   step.unsupported_unit                                        recognized and not read
> //   step.unknown_type, step.unknown_schema, step.deferred_content   not known, or not needed
> //   step.no_units, step.mixed_units, step.edge_direction, step.coincident_vertices,
> //   step.edge_curve_not_closed, step.shared_solid, step.placement_order,
> //   step.occurrence_without_placement, step.assembly_cycle, step.no_product_structure,
> //   step.solid_without_representation, step.limit
> #pragma once
>
> #include <memory>
> #include <string_view>
>
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/io/importer.h"
>
> namespace fg::step {
>
> std::unique_ptr<io::Importer> make_importer();
>
> // Reads the text of a STEP file that is already in memory. `name` is used in reports only.
> io::ImportResult read(std::string_view bytes, std::string_view name, JobContext& job);
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[engine.cpp]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[reader.cpp]] - `imports` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `imports` [EXTRACTED]
- [[reader_test.cpp]] - `imports` [EXTRACTED]
- [[report_test.cpp]] - `imports` [EXTRACTED]
- [[spline_test.cpp]] - `imports` [EXTRACTED]
- [[string_view_38]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225