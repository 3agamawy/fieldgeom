---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 272"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_272
---

# OverlapCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::OverlapCheck` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:88)

```cpp
// Which solids are searched for a surface that passes through itself (face_set.crossing).
enum class OverlapCheck : std::uint8_t {
  All,      // every solid (plans/P6.md, item 4)
  Freeform  // only solids with a freeform face, the way before
};
```
<!-- context:end -->

## Connections
- [[All_2]] - `case_of` [EXTRACTED]
- [[Config]] - `references` [EXTRACTED]
- [[EngineConfig]] - `references` [EXTRACTED]
- [[FaceSetOptions]] - `references` [EXTRACTED]
- [[Freeform_1]] - `case_of` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[overlap_check()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_272