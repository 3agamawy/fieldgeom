---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# pieces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:55)

```cpp
  // An edge on a B-spline curve, a hyperbola or a parabola: its pieces in Data::curves. Then
  // `st` says nothing.
  std::uint32_t pieces = kNoIndex;
```
<!-- context:end -->

## Connections
- [[PEdge]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader