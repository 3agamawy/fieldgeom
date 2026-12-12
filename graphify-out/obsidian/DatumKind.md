---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Fixture Part Writers"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# DatumKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::DatumKind` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:90](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:90)

```cpp
// Reference geometry: a named point, axis, plane or coordinate system. The numbers are in world
// millimetres, and each may be a parameter:
//   point  x, y, z
//   axis   a point on it, then its direction
//   plane  a point on it, then its normal
//   frame  the origin, then the x, y and z axes (as a Transform node takes them)
enum class DatumKind : std::uint8_t { Point, Axis, Plane, Frame };
```
<!-- context:end -->

## Connections
- [[Axis_5]] - `case_of` [EXTRACTED]
- [[Datum]] - `references` [EXTRACTED]
- [[Frame_11]] - `case_of` [EXTRACTED]
- [[Plane_7]] - `case_of` [EXTRACTED]
- [[Point_19]] - `case_of` [EXTRACTED]
- [[datum_arg_count()]] - `references` [EXTRACTED]
- [[datum_name()]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers