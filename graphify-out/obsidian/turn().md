---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Fixture Solid Builders"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# turn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:27)

```cpp
inline IVec3 turn(const Frame3& f, const IVec3& l) {
  return l.x * IVec3(f.x) + l.y * IVec3(f.y) + l.z * IVec3(f.z);
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders