---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# .face_gaps()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::face_gaps` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:121](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:121)

```cpp
  // The faces with a gap, as (Model::faces index, gap in mm), largest first.
  std::vector<std::pair<std::uint32_t, double>> face_gaps() const;
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17