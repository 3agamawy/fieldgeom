---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 314"
location: "L198"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_314
---

# SurfacePath

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfacePath` · in [[engine.h]] · [include/fieldgeom/api/engine.h:198](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:198)

```cpp
// The three ways a surface is formed for the eye (docs/specs/PHASE_1_5.md, #8). They stand side
// by side: none replaces another, and a client chooses one for each picture.
enum class SurfacePath : std::uint8_t {
  Mesh,       // today's: triangles made from the field and checked against it (Engine::surface)
  Direct,     // plan A: the field is asked along the rays of one view (Engine::view_direct)
  Witnesses,  // plan B: points on the surface with their records, kept (Engine::witnesses)
};
```
<!-- context:end -->

## Connections
- [[8. Three ways to form the surface, side by side_1]] - `references` [INFERRED]
- [[Direct_2]] - `case_of` [EXTRACTED]
- [[Mesh_2]] - `case_of` [EXTRACTED]
- [[Witnesses_1]] - `case_of` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_314