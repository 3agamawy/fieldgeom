---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 439"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_439
---

# Plane

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:67)

```cpp
// The pixels of an orthographic camera as a plane.
struct Plane {
  Vec3 origin;  // the middle of pixel (0, 0)
  Vec3 across;  // one pixel to the right, mm
  Vec3 down;    // one pixel down, mm
  Vec3 way;
  double pixel = 0.0;  // the side of a pixel, mm
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[across]] - `defines` [EXTRACTED]
- [[down]] - `defines` [EXTRACTED]
- [[origin_4]] - `defines` [EXTRACTED]
- [[pixel_1]] - `defines` [EXTRACTED]
- [[plane_of()]] - `references` [EXTRACTED]
- [[seen()]] - `references` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[way_9]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_439