---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# make_stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:26)

```cpp
// The stretch of its curve that an edge covers, from the vertex where the parameter is lowest.
// False when the edge has no exact curve or its numbers describe no stretch.
bool make_stretch(const Model& m, const Edge& e, Stretch& st) {
  if (e.curve >= m.curves.size() || e.v0 >= m.vertices.size() || e.v1 >= m.vertices.size()) {
    return false;
  }
  const Curve& c = m.curves[e.curve];
  if (!is_exact(c.kind)) {
    return false;
  }
  st.kind = c.kind;
  st.frame = c.frame;
  const Vec3 from = to_local(c.frame, m.vertices[e.same_sense ? e.v0 : e.v1].point);
  const Vec3 to = to_local(c.frame, m.vertices[e.same_sense ? e.v1 : e.v0].point);
  if (c.kind == CurveKind::Line) {
    st.t0 = from.x;
    st.t1 = to.x;
    return std::isfinite(st.t0) && std::isfinite(st.t1) && st.t0 < st.t1;
  }
  st.a = c.params[0];
  st.b = c.kind == CurveKind::Circle ? c.params[0] : c.params[1];
  if (!(st.a > 0.0 && st.b > 0.0 && std::isfinite(st.a) && std::isfinite(st.b))) {
    return false;
  }
  st.d0 = {from.x / st.a, from.y / st.b};
  st.d1 = {to.x / st.a, to.y / st.b};
  const auto usable = [](const Dir2& d) {
    const double len = std::hypot(d.c, d.s);
    return std::isfinite(len) && len > 1e-6;
  };
  if (!usable(st.d0) || !usable(st.d1)) {
    return false;
  }
  if (e.v0 == e.v1) {
    st.sweep = Sweep::Full;
    st.d1 = st.d0;
    return true;
  }
  // Less or more than half a turn: the sign of the cross product, taken on intervals because
  // on_stretch reads the two directions as exact numbers.
  const Interval turn =
      Interval(st.d0.c) * Interval(st.d1.s) - Interval(st.d0.s) * Interval(st.d1.c);
  if (turn.lo() > 0.0) {
    st.sweep = Sweep::Minor;
  } else if (turn.hi() < 0.0) {
    st.sweep = Sweep::Major;
  } else if (st.d0.c * st.d1.c + st.d0.s * st.d1.s < 0.0) {
    st.sweep = Sweep::Half;
  } else if (std::fabs(e.t1 - e.t0) > kPi) {
    st.sweep = Sweep::Full;
    st.d1 = st.d0;
  } else {
    return false;  // two vertices in one place
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-edge()_4]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Edge_8]] - `references` [EXTRACTED]
- [[Model_7]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[is_exact()_1]] - `calls` [INFERRED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_151