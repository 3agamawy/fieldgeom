---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Community 322"
location: "L306"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# stretch_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:306](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:306)

```cpp
Box3 stretch_box(const Stretch& st) {
  const Box3 whole = box_of(st);
  if (st.kind == CurveKind::Line || st.sweep == Sweep::Full) {
    return whole;
  }
  // Along each axis the curve is origin + (a x_i, b y_i) . (cos t, sin t): highest where (cos t,
  // sin t) points along (a x_i, b y_i), lowest where it points the other way. The stretch reaches
  // farthest there, if it passes that place, and otherwise at one of its ends.
  const IVec3 ends = hull(start_of(st), end_of(st));
  Box3 out = ends.box();
  const Frame3& f = st.frame;
  const double xs[3] = {f.x.x, f.x.y, f.x.z};
  const double ys[3] = {f.y.x, f.y.y, f.y.z};
  const double os[3] = {f.origin.x, f.origin.y, f.origin.z};
  double* lo[3] = {&out.lo.x, &out.lo.y, &out.lo.z};
  double* hi[3] = {&out.hi.x, &out.hi.y, &out.hi.z};
  for (int i = 0; i < 3; ++i) {
    const Interval c = Interval(st.a) * Interval(xs[i]);
    const Interval s = Interval(st.b) * Interval(ys[i]);
    const Interval far = Interval(extent(st.a, st.b, xs[i], ys[i]));
    if (on_stretch(st, c, s) != Tri::No) {
      *hi[i] = std::max(*hi[i], (Interval(os[i]) + far).hi());
    }
    if (on_stretch(st, -c, -s) != Tri::No) {
      *lo[i] = std::min(*lo[i], (Interval(os[i]) - far).lo());
    }
  }
  const auto within = [](const Box3& a, const Box3& b) {
    return Box3{{std::max(a.lo.x, b.lo.x), std::max(a.lo.y, b.lo.y), std::max(a.lo.z, b.lo.z)},
                {std::min(a.hi.x, b.hi.x), std::min(a.hi.y, b.hi.y), std::min(a.hi.z, b.hi.z)}};
  };
  out = within(out, whole);
  if (st.sweep != Sweep::Minor) {
    return out;
  }
  // On the unit circle that the curve is a stretched picture of, the arc lies between its chord and
  // the chord moved outwards by the height of the arc.
  const auto unit = [](const Dir2& d, Interval& c, Interval& s) {
    const Interval len = sqrt(sqr(Interval(d.c)) + sqr(Interval(d.s)));
    if (!(len.lo() > 0.0)) {
      return false;
    }
    c = Interval(d.c) / len;
    s = Interval(d.s) / len;
    return true;
  };
  Interval c0, s0, c1, s1;
  if (!unit(st.d0, c0, s0) || !unit(st.d1, c1, s1)) {
    return out;
  }
  const Interval c = c0 + c1;
  const Interval s = s0 + s1;
  const Interval len = sqrt(sqr(c) + sqr(s));
  if (!(len.lo() > 0.0)) {
    return out;
  }
  const Interval height = max(Interval(1.0) - Interval(0.5) * len, Interval(0.0)) / len;
  const IVec3 rise = (Interval(st.a) * height * c) * IVec3(st.frame.x) +
                     (Interval(st.b) * height * s) * IVec3(st.frame.y);
  const IVec3 from = start_of(st);
  const IVec3 to = end_of(st);
  return within(out, hull(hull(from, to).box(), hull(from + rise, to + rise).box()));
}
```
<!-- context:end -->

## Connections
- [[dot-box()_3]] - `calls` [INFERRED]
- [[dot-hierarchies()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[1. A box far too large around a part with slightly sloped walls]] - `references` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[box_of()_2]] - `calls` [EXTRACTED]
- [[end_of()_1]] - `calls` [EXTRACTED]
- [[extent()]] - `calls` [EXTRACTED]
- [[face_box()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[on_stretch()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322