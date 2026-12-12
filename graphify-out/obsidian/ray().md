---
source_file: "src/view/camera.cpp"
type: "code"
community: "Community 410"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_410
---

# ray()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[camera.cpp]] · [src/view/camera.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/camera.cpp:39)

```cpp
Ray ray(const Camera& camera, double column, double row) {
  const Axes a = axes(camera);
  const double tall = camera.height;
  const double wide = tall * static_cast<double>(camera.width) / static_cast<double>(camera.rows);
  const double u = (column / static_cast<double>(camera.width) - 0.5) * wide;
  const double v = (0.5 - row / static_cast<double>(camera.rows)) * tall;
  if (!camera.perspective) {
    return {camera.eye + u * a.right + v * a.up, a.forward};
  }
  const Vec3 way = a.forward + u * a.right + v * a.up;
  return {camera.eye, way / norm(way)};
}
```
<!-- context:end -->

## Connections
- [[Camera_6]] - `references` [EXTRACTED]
- [[axes()]] - `calls` [EXTRACTED]
- [[camera.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_410