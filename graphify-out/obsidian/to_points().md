---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L677"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# to_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:677](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:677)

```cpp
double to_points(const std::vector<Vec3>& points, Vec3 p) {
  double best = 1e300;
  for (const Vec3& q : points) {
    best = std::min(best, dot(p - q, p - q));
  }
  return std::sqrt(best);
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[expect_body()]] - `calls` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[vector_111]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354