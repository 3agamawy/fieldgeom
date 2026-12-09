---
source_file: "apps/service/face.h"
type: "code"
community: "Community 169"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# face.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/face.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.h) · 19 lines

Recent commits:

- 2026-12-09 · `70abaecd8` · Viewer: a picked face gives the numbers of the file (item 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The numbers of one face of an imported part, as the file gives them, for the page's panel
// (plans/VIEWER_FIXES.md, item 10). Read only: nothing here names a chamfer or a round.
```

> [!abstract]- Full source (19 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The numbers of one face of an imported part, as the file gives them, for the page's panel
> // (plans/VIEWER_FIXES.md, item 10). Read only: nothing here names a chamfer or a round.
> #pragma once
>
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/core/json.h"
>
> namespace fg::service {
>
> // Writes the face as an object: its surface in the model's frame (a plane's point and normal, a
> // cylinder's axis and radius, a cone's axis, apex, half angle and the radii at its two ends, a
> // sphere's centre and radius, a torus's two radii, a freeform surface's kind, degrees and counts),
> // its edges with kind and length or radius, and the faces that share an edge with it. False,
> // writing nothing, when the patch is not a face of a file the scene read.
> bool face_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w);
>
> }  // namespace fg::service
> ```
<!-- context:end -->

## Connections
- [[face.cpp]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169