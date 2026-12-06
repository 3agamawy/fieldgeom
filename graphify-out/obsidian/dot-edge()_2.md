---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L760"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:760](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:760)

```cpp
  void edge(std::uint32_t index) {
    if (!known(index < m_.edges.size())) {
      return;
    }
    if (!first(edge_numbers_, next_edge_, index)) {
      return;
    }
    const Edge& e = m_.edges[index];
    vertex(e.v0);
    vertex(e.v1);
    f64(e.t0);
    f64(e.t1);
    flag(e.same_sense);
    if (!known(e.curve < m_.curves.size())) {
      return;
    }
    const Curve& c = m_.curves[e.curve];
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
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-first()]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-frame()_1]] - `calls` [EXTRACTED]
- [[dot-known()_1]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-u32()]] - `calls` [EXTRACTED]
- [[dot-u8()]] - `calls` [EXTRACTED]
- [[dot-vec()]] - `calls` [EXTRACTED]
- [[dot-vertex()_1]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data