---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# distance_to_polyline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:114)

```cpp
double distance_to_polyline(Vec3 p, const std::vector<Vec3>& line) {
  double best = INFINITY;
  for (std::size_t i = 0; i + 1 < line.size(); ++i) {
    best = std::min(best, distance_to_segment(p, line[i], line[i + 1]));
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[distance_to_segment()]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests