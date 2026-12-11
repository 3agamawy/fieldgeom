---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 212"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# overlap_check

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:54](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:54)

```cpp
  // Which solids of a loaded file are searched for a surface that passes through itself
  // (face_set.crossing): every solid, or only those with freeform faces, the way before.
  brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
```
<!-- context:end -->

## Connections
- [[EngineConfig]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212