---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# .gaps_near()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::gaps_near` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:133](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:133)

```cpp
  // What the file's gaps add to both ends of a distance at p whose upper end, gaps left out, is
  // `upper`: twice the largest gap of the faces that could be the nearest there, and the rounding
  // of frames. Never more than what they add anywhere on the solid. A sample's `gaps`.
  double gaps_near(const Vec3& p, double upper) const;
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17