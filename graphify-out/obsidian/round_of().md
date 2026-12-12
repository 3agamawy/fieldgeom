---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# round_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:41)

```cpp
bool round_of(const brep::Surface& s, Round& out) {
  if (s.kind != brep::SurfaceKind::Cylinder && s.kind != brep::SurfaceKind::Cone) return false;
  out.o = s.frame.origin;
  out.z = s.frame.z;
  out.x = s.frame.x;
  out.y = s.frame.y;
  out.r0 = s.params[0];
  out.k = s.kind == brep::SurfaceKind::Cone ? std::tan(s.params[1]) : 0.0;
  return std::isfinite(out.r0) && std::isfinite(out.k) && out.r0 >= 0.0;
}
```
<!-- context:end -->

## Connections
- [[dot-group()]] - `calls` [EXTRACTED]
- [[Round]] - `references` [EXTRACTED]
- [[Surface_20]] - `references` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306