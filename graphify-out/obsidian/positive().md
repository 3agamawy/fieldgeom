---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# positive()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:31)

```cpp
inline Tri positive(const Interval& v) {
  return v.lo() > 0.0 ? Tri::Yes : (v.hi() < 0.0 ? Tri::No : Tri::Maybe);
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[on_path()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry