---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Fixture Solid Builders"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# both()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:34)

```cpp
inline Tri both(Tri a, Tri b) {
  if (a == Tri::No || b == Tri::No) {
    return Tri::No;
  }
  return (a == Tri::Yes && b == Tri::Yes) ? Tri::Yes : Tri::Maybe;
}
```
<!-- context:end -->

## Connections
- [[Tri]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[in_torus()]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders