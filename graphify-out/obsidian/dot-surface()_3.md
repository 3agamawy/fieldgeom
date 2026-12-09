---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 196"
location: "L1227"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1227](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1227)

```cpp
  void surface(std::uint32_t index) {
    if (!known(index < m_.surfaces.size())) {
      return;
    }
    const Surface& s = m_.surfaces[index];
    u8(static_cast<std::uint8_t>(s.kind));
    frame(s.frame);
    for (const double p : s.params) {
      f64(p);
    }
    flag(s.boxed);
    if (s.boxed) {
      vec(s.box.lo);
      vec(s.box.hi);
    }
    if (is_exact(s.kind) || !is_freeform(m_, s)) {
      return;
    }
    if (s.kind != SurfaceKind::BSpline) {
      curve(m_.curves[s.curve]);
      return;
    }
    const BSplineSurface& b = m_.spline_surfaces[s.spline];
    u32(b.degree_u);
    u32(b.degree_v);
    u32(b.rows);
    u32(static_cast<std::uint32_t>(b.points.size()));
    for (const Vec3& p : b.points) {
      vec(p);
    }
    for (const std::vector<double>* list : {&b.weights, &b.knots_u, &b.knots_v}) {
      u32(static_cast<std::uint32_t>(list->size()));
      for (const double v : *list) {
        f64(v);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-frame()_1]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-u32()]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[dot-vec()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[is_exact()_1]] - `calls` [INFERRED]
- [[is_freeform()]] - `calls` [INFERRED]
- [[uint32_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196