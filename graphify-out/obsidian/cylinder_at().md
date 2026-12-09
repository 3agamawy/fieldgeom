---
source_file: "tests/brep_support.h"
type: "code"
community: "Diagnostics Counts"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# cylinder_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:73)

```cpp
// A cylinder about the line through `base` along the unit vector `axis`, between two heights.
inline NodeId cylinder_at(Graph& g, Vec3 base, Vec3 axis, double r, double h0, double h1) {
  const Vec3 x = any_perpendicular(axis);
  const Vec3 y = cross(axis, x);
  const Vec3 o = base + (0.5 * (h0 + h1)) * axis;
  const NodeId c = g.add(Kind::Cylinder, {}, {2 * r, h1 - h0});
  return g.add(Kind::Transform, {c},
               {o.x, o.y, o.z, x.x, x.y, x.z, y.x, y.y, y.z, axis.x, axis.y, axis.z});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_23]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[part_twin()]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts