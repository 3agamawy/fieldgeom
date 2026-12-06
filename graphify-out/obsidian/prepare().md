---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L317"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# prepare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:317](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:317)

```cpp
bool prepare(const Surface& s, SurfaceGeom& out) {
  out.kind = s.kind;
  out.frame = s.frame;
  out.r = out.big = out.k = 0.0;
  const auto positive = [](double v) { return v > 0.0 && std::isfinite(v); };
  switch (s.kind) {
    case SurfaceKind::Plane:
      return true;
    case SurfaceKind::Sphere:
    case SurfaceKind::Cylinder:
      out.r = s.params[0];
      return positive(out.r);
    case SurfaceKind::Cone:
      out.r = s.params[0];
      // The one place a tangent is taken: once, when the solid is prepared. From here on the
      // cone is the surface whose radius at height v is r + k v.
      out.k = std::tan(s.params[1]);
      return out.r >= 0.0 && std::isfinite(out.r) && s.params[1] > 0.0 && positive(out.k);
    case SurfaceKind::Torus:
      out.big = s.params[0];
      out.r = s.params[1];
      return positive(out.r) && std::isfinite(out.big) && out.big > out.r;
    default:
      return false;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-run()_2]] - `calls` [INFERRED]
- [[Surface_5]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers