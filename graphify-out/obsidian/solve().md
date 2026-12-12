---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# solve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:182](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:182)

```cpp
// ------------------------------------------------------------------------- followed curves
bool solve(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& rhs, Vec3& x) {
  const double det = dot(a, cross(b, c));
  if (std::fabs(det) < 1e-9) return false;
  x = (rhs.x * cross(b, c) + rhs.y * cross(c, a) + rhs.z * cross(a, b)) / det;
  return true;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[common_point()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[settle()_1]] - `calls` [EXTRACTED]
- [[touching_point()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20