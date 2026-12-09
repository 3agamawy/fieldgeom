---
source_file: "tests/stl_test.cpp"
type: "code"
community: "Community 267"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# area()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl_test.cpp]] · [tests/stl_test.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stl_test.cpp:44)

```cpp
double area(const TriangleMesh& m) {
  double sum = 0.0;
  for (std::size_t i = 0; i < m.triangles.size(); i += 3) {
    const Vec3& a = m.points[m.triangles[i]];
    sum += 0.5 * norm(cross(m.points[m.triangles[i + 1]] - a, m.points[m.triangles[i + 2]] - a));
  }
  return sum;
}
```
<!-- context:end -->

## Connections
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[TEST()_15]] - `calls` [INFERRED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[stl_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267