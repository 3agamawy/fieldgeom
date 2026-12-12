---
source_file: "src/io/report.cpp"
type: "code"
community: "Community 50"
location: "L14"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_50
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
- [[edges_8]] - `defines` [EXTRACTED]
- [[edges_by_kind]] - `defines` [EXTRACTED]
- [[edges_not_measured]] - `defines` [EXTRACTED]
- [[faces_20]] - `defines` [EXTRACTED]
- [[faces_beyond_edges]] - `defines` [EXTRACTED]
- [[faces_by_kind]] - `defines` [EXTRACTED]
- [[faces_not_exact_1]] - `defines` [EXTRACTED]
- [[measured_tolerance]] - `defines` [EXTRACTED]
- [[open_shells]] - `defines` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[shells_2]] - `defines` [EXTRACTED]
- [[solids_9]] - `defines` [EXTRACTED]
- [[totals_of()]] - `references` [EXTRACTED]
- [[uint64_t_67]] - `references` [EXTRACTED]
- [[unmeasured]] - `defines` [EXTRACTED]
- [[vertices_2]] - `defines` [EXTRACTED]
- [[write_summary()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_50