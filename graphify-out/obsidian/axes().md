---
source_file: "src/view/camera.cpp"
type: "code"
community: "Community 410"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_410
---

# axes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[camera.cpp]] · [src/view/camera.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/camera.cpp:17)

```cpp
Axes axes(const Camera& c) {
  Axes a;
  const Vec3 look = c.target - c.eye;
  const double far = norm(look);
  if (!(far > 0.0) || !std::isfinite(far)) return a;
  a.forward = look / far;
  const Vec3 side = cross(a.forward, c.up);
  const double wide = norm(side);
  if (!(wide > 1e-12 * (1.0 + norm(c.up))) || !std::isfinite(wide)) return a;
  a.right = side / wide;
  a.up = cross(a.right, a.forward);
  a.ok = true;
  return a;
}
```
<!-- context:end -->

## Connections
- [[Axes]] - `references` [EXTRACTED]
- [[Camera_6]] - `references` [EXTRACTED]
- [[camera.cpp]] - `contains` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[ray()]] - `calls` [EXTRACTED]
- [[valid()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_410