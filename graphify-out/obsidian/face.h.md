---
source_file: "apps/service/face.h"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# face.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/face.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.h) · 26 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The numbers of one face of an imported part, as the file gives them, for the page's panel
// (plans/VIEWER_FIXES.md, item 10). Read only: nothing here names a chamfer or a round.
```

> [!abstract]- Full source (26 lines)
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
> // The same for a face of a basic shape of a design: the shape with its sizes as the design states
> // them, each with the parameter that holds it, the feature that names the face with its note, and,
> // where the faces of the design were worked out, the face as it is on the finished part: its
> // surface, the edges where it meets other shapes, and those shapes. False, writing nothing, when
> // the patch is not a face of a basic shape.
> bool design_face_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w);
>
> }  // namespace fg::service
> ```
<!-- context:end -->

## Connections
- [[face.cpp]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294