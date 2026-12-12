---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 246"
location: "L347"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# .camera()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:347](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:347)

```cpp
  view::Camera camera(const fg::Box3& box, const Vec3& from) const {
    const Vec3 centre = 0.5 * (box.lo + box.hi);
    const double reach = norm(box.hi - box.lo);
    view::Camera c;
    c.target = centre;
    c.eye = centre + (1.5 * reach / norm(from)) * from;
    c.height = 1.05 * reach;
    if (std::abs(from.x) < 1e-9 && std::abs(from.y) < 1e-9) c.up = {0.0, 1.0, 0.0};
    c.rows = rows;
    c.width = rows * 4 / 3;
    return c;
  }
```
<!-- context:end -->

## Connections
- [[Bench]] - `method` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Camera_5]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_246