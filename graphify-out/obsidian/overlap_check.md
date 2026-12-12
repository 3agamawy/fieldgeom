---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 363"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_363
---

# overlap_check

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:59)

```cpp
  // Which solids of a loaded file are searched for a surface that passes through itself
  // (face_set.crossing): every solid, or only those with freeform faces, the way before.
  brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
```
<!-- context:end -->

## Connections
- [[EngineConfig]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_363