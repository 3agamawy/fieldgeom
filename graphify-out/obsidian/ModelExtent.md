---
source_file: "include/fieldgeom/io/report.h"
type: "code"
community: "Inspect Report Writer"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# ModelExtent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::ModelExtent` · in [[report.h]] · [include/fieldgeom/io/report.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/report.h:25)

```cpp
// How far a model reaches. The boxes hold vertices and edges. They are exact along lines,
// circles and ellipses and within the chord tolerance along B-spline edges. A face on a sphere,
// a torus or a surface that is not exact can reach beyond its edges: the counts in each Extent
// say how many such faces there are, and how many edges could not be measured at all.
struct ModelExtent {
  double chord_tolerance = kBoxTolerance;
  std::vector<std::vector<brep::Extent>> solids;  // [part][solid], in the part's own frame
  // Every part wherever the assembly places it, in the frame of the roots. Its two counts take
  // every solid once, however often it is placed.
  brep::Extent total;
  std::uint64_t placed_parts = 0;  // how often a part with solids is placed
  // False: so much is placed that some solids were taken by the corners of their own box. The
  // total can then be too large, never too small.
  bool tight = true;
  bool complete = true;  // false: the assembly has more nodes than were visited
};
```
<!-- context:end -->

## Connections
- [[Extent]] - `references` [EXTRACTED]
- [[chord_tolerance]] - `defines` [EXTRACTED]
- [[complete_2]] - `defines` [EXTRACTED]
- [[measure()]] - `references` [EXTRACTED]
- [[placed_parts]] - `defines` [EXTRACTED]
- [[report.h]] - `contains` [EXTRACTED]
- [[report_json()]] - `references` [EXTRACTED]
- [[report_text()]] - `references` [EXTRACTED]
- [[solids_2]] - `defines` [EXTRACTED]
- [[tight]] - `defines` [EXTRACTED]
- [[total]] - `defines` [EXTRACTED]
- [[totals_of()]] - `references` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]
- [[view_model_json()]] - `references` [EXTRACTED]
- [[view_page()]] - `references` [EXTRACTED]
- [[write_parts()]] - `references` [EXTRACTED]
- [[write_summary()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer