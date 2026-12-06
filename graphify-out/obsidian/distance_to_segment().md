---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L107"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# distance_to_segment()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:107](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:107)

```cpp
double distance_to_segment(Vec3 p, Vec3 a, Vec3 b) {
  const Vec3 d = b - a;
  const double len2 = dot(d, d);
  const double s = len2 > 0.0 ? std::clamp(dot(p - a, d) / len2, 0.0, 1.0) : 0.0;
  return norm(p - (a + s * d));
}
```
<!-- context:end -->

## Connections
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[distance_to_polyline()]] - `calls` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]
- [[norm()_1]] - `calls` [INFERRED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests