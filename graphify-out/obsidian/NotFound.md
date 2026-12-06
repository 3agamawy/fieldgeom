---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 176"
location: "L163"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_176
---

# NotFound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.h]] · [include/fieldgeom/graph/feature.h:163](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:163)

```cpp
  Waiting,   // found, but the feature or the face's node is suppressed
  Missing,   // the feature names the face, and its node was deleted
  NotFound,  // no such feature, or it has no face of that role and number
```
<!-- context:end -->

## Connections
- [[Found_1]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_176