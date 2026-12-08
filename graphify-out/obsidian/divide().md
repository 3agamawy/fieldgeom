---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# divide()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:38)

```cpp
IVec3 divide(const IVec3& v, const Interval& by) { return {v.x / by, v.y / by, v.z / by}; }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[add_box()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[end_of()_1]] - `calls` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [EXTRACTED]
- [[point_at()_3]] - `calls` [EXTRACTED]
- [[short_arc()]] - `calls` [EXTRACTED]
- [[start_of()_1]] - `calls` [EXTRACTED]
- [[travel_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6