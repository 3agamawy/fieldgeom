---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1290"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1290](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1290)

```cpp
  void curve(const Curve& c) {
    u8(static_cast<std::uint8_t>(c.kind));
    frame(c.frame);
    f64(c.params[0]);
    f64(c.params[1]);
    if (!known(c.spline < m_.splines.size())) {
      return;
    }
    const BSplineCurve& spline = m_.splines[c.spline];
    u32(spline.degree);
    u32(static_cast<std::uint32_t>(spline.points.size()));
    for (const Vec3& p : spline.points) {
      vec(p);
    }
    u32(static_cast<std::uint32_t>(spline.weights.size()));
    for (const double w : spline.weights) {
      f64(w);
    }
    u32(static_cast<std::uint32_t>(spline.knots.size()));
    for (const double k : spline.knots) {
      f64(k);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_1]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-frame()_1]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[dot-u32()]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[dot-vec()]] - `calls` [EXTRACTED]
- [[Curve_6]] - `references` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151