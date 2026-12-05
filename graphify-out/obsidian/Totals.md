---
source_file: "src/io/report.cpp"
type: "code"
community: "Report Totals"
location: "L14"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Report_Totals
---

# Totals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:14](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:14)

```cpp
struct Totals {
  std::uint64_t solids = 0, shells = 0, closed_solids = 0, open_shells = 0;
  std::uint64_t faces = 0, edges = 0, vertices = 0, faces_not_exact = 0;
  std::uint64_t faces_by_kind[brep::kSurfaceKindCount] = {};
  std::uint64_t edges_by_kind[brep::kCurveKindCount] = {};
  std::uint64_t faces_beyond_edges = 0, edges_not_measured = 0, unmeasured = 0;
  double measured_tolerance = 0.0;
};
```
<!-- context:end -->

## Connections
- [[closed_solids]] - `defines` [EXTRACTED]
- [[edges_3]] - `defines` [EXTRACTED]
- [[edges_by_kind_1]] - `defines` [EXTRACTED]
- [[edges_not_measured_2]] - `defines` [EXTRACTED]
- [[faces_3]] - `defines` [EXTRACTED]
- [[faces_beyond_edges_2]] - `defines` [EXTRACTED]
- [[faces_by_kind_1]] - `defines` [EXTRACTED]
- [[faces_not_exact]] - `defines` [EXTRACTED]
- [[measured_tolerance_2]] - `defines` [EXTRACTED]
- [[open_shells]] - `defines` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[shells_3]] - `defines` [EXTRACTED]
- [[solids_3]] - `defines` [EXTRACTED]
- [[totals_of()]] - `references` [EXTRACTED]
- [[uint64_t_12]] - `references` [EXTRACTED]
- [[unmeasured_1]] - `defines` [EXTRACTED]
- [[vertices_2]] - `defines` [EXTRACTED]
- [[write_summary()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Report_Totals