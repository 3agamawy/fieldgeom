---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 122"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# value

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:51)

```cpp
  // With d the true signed distance to the solid: d >= value.lo() when lower_ok, and
  // d <= value.hi() when upper_ok. Both are set unless a face that is not evaluated may be the
  // nearest one, or the solid is not closed.
  Interval value;
```
<!-- context:end -->

## Connections
- [[FaceSetSample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122