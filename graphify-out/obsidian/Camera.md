---
source_file: "include/fieldgeom/view/camera.h"
type: "code"
community: "Community 417"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_417
---

# Camera

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::Camera` · in [[camera.h]] · [include/fieldgeom/view/camera.h:13](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/camera.h:13)

```cpp
struct Camera {
  Vec3 eye;     // where the camera stands
  Vec3 target;  // a point it looks at
  Vec3 up{0.0, 0.0, 1.0};
  // Orthographic: `height` millimetres fill the picture from top to bottom, and every ray runs
  // along the viewing direction. Perspective: every ray leaves the eye, and `height` is the
  // height of the picture one millimetre in front of the eye.
  bool perspective = false;
  double height = 0.0;
  std::uint32_t width = 0;  // pixels across
  std::uint32_t rows = 0;   // pixels down
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[camera.h]] - `contains` [EXTRACTED]
- [[eye]] - `defines` [EXTRACTED]
- [[height_2]] - `defines` [EXTRACTED]
- [[perspective]] - `defines` [EXTRACTED]
- [[rows_3]] - `defines` [EXTRACTED]
- [[target_1]] - `defines` [EXTRACTED]
- [[uint32_t_86]] - `references` [EXTRACTED]
- [[up_2]] - `defines` [EXTRACTED]
- [[width_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_417