---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Community 108"
location: "L306"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_108
---

# stretch_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:306](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:306)

```cpp
Box3 stretch_box(const Stretch& st) {
  const Box3 whole = box_of(st);
  if (st.kind == CurveKind::Line || st.sweep != Sweep::Minor) {
    return whole;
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
    return whole;
  }
  const Interval c = c0 + c1;
  const Interval s = s0 + s1;
  const Interval len = sqrt(sqr(c) + sqr(s));
  if (!(len.lo() > 0.0)) {
    return whole;
  }
  const Interval height = max(Interval(1.0) - Interval(0.5) * len, Interval(0.0)) / len;
  const IVec3 out = (Interval(st.a) * height * c) * IVec3(st.frame.x) +
                    (Interval(st.b) * height * s) * IVec3(st.frame.y);
  const IVec3 from = start_of(st);
  const IVec3 to = end_of(st);
  const Box3 arc = hull(hull(from, to).box(), hull(from + out, to + out).box());
  return {{std::max(whole.lo.x, arc.lo.x), std::max(whole.lo.y, arc.lo.y),
           std::max(whole.lo.z, arc.lo.z)},
          {std::min(whole.hi.x, arc.hi.x), std::min(whole.hi.y, arc.hi.y),
           std::min(whole.hi.z, arc.hi.z)}};
}
```
<!-- context:end -->

## Connections
- [[dot-hierarchies()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[box_of()]] - `calls` [EXTRACTED]
- [[end_of()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_108