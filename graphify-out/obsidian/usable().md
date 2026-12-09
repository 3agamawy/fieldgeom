---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 173"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# usable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:15](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:15)

```cpp
bool usable(const BSplineCurve& c) {
  return c.degree >= 1 && c.degree <= kMaxDegree && c.points.size() > c.degree &&
         c.knots.size() == c.points.size() + c.degree + 1 &&
         (c.weights.empty() || c.weights.size() == c.points.size());
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `calls` [EXTRACTED]
- [[is_closed()]] - `calls` [EXTRACTED]
- [[parameter_of()_1]] - `calls` [EXTRACTED]
- [[point_at()_2]] - `calls` [EXTRACTED]
- [[point_on()]] - `calls` [EXTRACTED]
- [[steps_along()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173