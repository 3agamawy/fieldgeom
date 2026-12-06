---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# length_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:122)

```cpp
double length_of(const std::vector<Vec3>& line) {
  double sum = 0.0;
  for (std::size_t i = 0; i + 1 < line.size(); ++i) sum += norm(line[i + 1] - line[i]);
  return sum;
}
```
<!-- context:end -->

## Connections
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_1]] - `calls` [INFERRED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests