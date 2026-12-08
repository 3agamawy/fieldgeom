---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 207"
location: "L839"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# to_segment()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:839](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:839)

```cpp
// ------------------------------------------------------------------------------- short arcs
double to_segment(const Vec3& a, const Vec3& b, const Vec3& p) {
  const Vec3 d = b - a;
  const double s = std::clamp(dot(p - a, d) / dot(d, d), 0.0, 1.0);
  return norm(p - (a + s * d));
}
```
<!-- context:end -->

## Connections
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[norm()_1]] - `calls` [INFERRED]
- [[to_stand_in()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207