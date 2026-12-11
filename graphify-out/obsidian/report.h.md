---
source_file: "include/fieldgeom/io/report.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# report.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/io/report.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/report.h) · 45 lines

Recent commits:

- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `1f4a21ed9` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The inspection report of an import: what `fg inspect` prints and what a viewer shows beside
// the model. Its JSON form is fixed: the same import gives the same bytes on every run and with
// every compiler. It names the file without its directories.
```

> [!abstract]- Full source (45 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The inspection report of an import: what `fg inspect` prints and what a viewer shows beside
> // the model. Its JSON form is fixed: the same import gives the same bytes on every run and with
> // every compiler. It names the file without its directories.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/io/importer.h"
>
> namespace fg::io {
>
> // 2: the edges are counted for hyperbolas and parabolas too.
> inline constexpr int kReportVersion = 2;
> // The chord tolerance, in millimetres, at which B-spline, hyperbola and parabola edges are
> // measured for the boxes.
> inline constexpr double kBoxTolerance = 0.001;
>
> // How far a model reaches. The boxes hold vertices and edges. They are exact along lines,
> // circles and ellipses and within the chord tolerance along the other edges. A face on a sphere,
> // a torus or a surface that is not exact can reach beyond its edges: the counts in each Extent
> // say how many such faces there are, and how many edges could not be measured at all.
> struct ModelExtent {
>   double chord_tolerance = kBoxTolerance;
>   std::vector<std::vector<brep::Extent>> solids;  // [part][solid], in the part's own frame
>   // Every part wherever the assembly places it, in the frame of the roots. Its two counts take
>   // every solid once, however often it is placed.
>   brep::Extent total;
>   std::uint64_t placed_parts = 0;  // how often a part with solids is placed
>   // False: so much is placed that some solids were taken by the corners of their own box. The
>   // total can then be too large, never too small.
>   bool tight = true;
>   bool complete = true;  // false: the assembly has more nodes than were visited
> };
> ModelExtent measure(const ImportResult& r, double chord_tolerance = kBoxTolerance);
>
> std::string report_json(const ImportResult& r, const ModelExtent& extent);
> // The same for reading at a terminal.
> std::string report_text(const ImportResult& r, const ModelExtent& extent);
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[ModelExtent]] - `contains` [EXTRACTED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[report.cpp]] - `imports` [EXTRACTED]
- [[report_test.cpp]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344