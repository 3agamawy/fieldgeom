---
source_file: "include/fieldgeom/view/camera.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# camera.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/view/camera.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/camera.h) · 39 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A camera, and the ray through each of its pixels (docs/specs/PHASE_1_5.md, step #8). The same
// camera goes to every way of forming the surface, so that their pictures can be compared.
```

> [!abstract]- Full source (39 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A camera, and the ray through each of its pixels (docs/specs/PHASE_1_5.md, step #8). The same
> // camera goes to every way of forming the surface, so that their pictures can be compared.
> #pragma once
>
> #include <cstdint>
>
> #include "fieldgeom/core/vec.h"
>
> namespace fg::view {
>
> struct Camera {
>   Vec3 eye;     // where the camera stands
>   Vec3 target;  // a point it looks at
>   Vec3 up{0.0, 0.0, 1.0};
>   // Orthographic: `height` millimetres fill the picture from top to bottom, and every ray runs
>   // along the viewing direction. Perspective: every ray leaves the eye, and `height` is the
>   // height of the picture one millimetre in front of the eye.
>   bool perspective = false;
>   double height = 0.0;
>   std::uint32_t width = 0;  // pixels across
>   std::uint32_t rows = 0;   // pixels down
> };
>
> struct Ray {
>   Vec3 origin;
>   Vec3 way;  // of unit length
> };
>
> // False: the camera describes no picture. It has no size, it stands on its target, or `up` runs
> // along the viewing direction.
> bool valid(const Camera& camera);
>
> // The ray through the point (column, row) of the picture, counted in pixels from the top left
> // corner: (i + 0.5, j + 0.5) is the middle of pixel (i, j). The camera must be valid.
> Ray ray(const Camera& camera, double column, double row);
>
> }  // namespace fg::view
> ```
<!-- context:end -->

## Connections
- [[Camera]] - `contains` [EXTRACTED]
- [[Ray]] - `contains` [EXTRACTED]
- [[camera.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[spans.h]] - `imports` [EXTRACTED]
- [[surface_paths.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[view_test.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344