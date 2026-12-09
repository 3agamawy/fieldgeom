---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 173"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# low()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:20)

```cpp
double low(const BSplineCurve& c) { return c.knots[c.degree]; }
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[is_closed()]] - `calls` [EXTRACTED]
- [[parameter_of()_1]] - `calls` [EXTRACTED]
- [[point_at()_2]] - `calls` [EXTRACTED]
- [[point_on()]] - `calls` [EXTRACTED]
- [[spline_polyline()]] - `calls` [EXTRACTED]
- [[stretch()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173