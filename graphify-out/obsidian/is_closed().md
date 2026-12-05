---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Edge Tessellation"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# is_closed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:200](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:200)

```cpp
bool is_closed(const BSplineCurve& c) noexcept {
  if (!usable(c)) return false;
  const Vec3 a = point_at(c, low(c));
  const Vec3 b = point_at(c, high(c));
  double size = 0.0;
  for (const Vec3& q : c.points) size = std::max(size, norm(q - a));
  return norm(b - a) <= 1e-7 * size;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[high()_1]] - `calls` [EXTRACTED]
- [[low()_1]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[usable()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation