---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Community 45"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_45
---

# Face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::Coverage::Face` · in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:79)

```cpp
  struct Face {
    graph::FaceOrigin face;
    graph::Owner owner;  // feature id 0 in `unrecognised`
  };
```
<!-- context:end -->

## Connections
- [[Coverage_1]] - `contains` [EXTRACTED]
- [[FaceOrigin]] - `references` [EXTRACTED]
- [[Owner]] - `references` [EXTRACTED]
- [[face_36]] - `defines` [EXTRACTED]
- [[owner_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_45