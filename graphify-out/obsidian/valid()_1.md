---
source_file: "src/view/camera.cpp"
type: "code"
community: "Community 410"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_410
---

# valid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[camera.cpp]] · [src/view/camera.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/camera.cpp:34)

```cpp
bool valid(const Camera& camera) {
  return camera.width > 0 && camera.rows > 0 && camera.height > 0.0 &&
         std::isfinite(camera.height) && is_finite(camera.eye) && axes(camera).ok;
}
```
<!-- context:end -->

## Connections
- [[Camera_6]] - `references` [EXTRACTED]
- [[axes()]] - `calls` [EXTRACTED]
- [[camera.cpp]] - `contains` [EXTRACTED]
- [[direct_view()]] - `calls` [INFERRED]
- [[is_finite()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_410