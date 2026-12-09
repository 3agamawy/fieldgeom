---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 256"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_256
---

# alone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:123](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:123)

```cpp
// A model whose only face is the whole surface.
Model alone(const BSplineSurface& s) {
  Model m;
  m.spline_surfaces.push_back(s);
  Surface surface;
  surface.kind = SurfaceKind::BSpline;
  surface.spline = 0;
  m.surfaces.push_back(surface);
  Face face;
  face.surface = 0;
  m.faces.push_back(face);
  return m;
}
```
<!-- context:end -->

## Connections
- [[BSplineSurface]] - `references` [EXTRACTED]
- [[Model_10]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_256