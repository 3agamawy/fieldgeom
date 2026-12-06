---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L63"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# cross_edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:63](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:63)

```cpp
// Adds to `count` the crossings of one edge with the path. False: cannot tell.
//
// The two ends of the edge say whether the number of crossings is odd or even. The places where
// the curve passes through the plane say where the crossings are. A place that is certainly on
// the edge is one crossing. Whatever the ends then still ask for lies at the places that could
// not be told apart from an end, and counts only when all of those are on the same side of the
// path's own ends.
bool cross_edge(const FaceSet::Data& d, const PEdge& e, const Path& path, int& count) {
  const Stretch& st = e.st;
  const bool line = st.kind == CurveKind::Line;
  const bool closed = !line && st.sweep == Sweep::Full;
  IVec3 unsure[6];
  int unsure_count = 0;
  int parity = 0;
  IVec3 p0;
  IVec3 p1;
  Interval g0;
  Interval g1;
  if (!closed) {
    p0 = IVec3(d.vertices[e.v0].point);
    p1 = IVec3(d.vertices[e.v1].point);
    g0 = dot(p0 - path.a, path.m);
    g1 = dot(p1 - path.a, path.m);
    bool unsure0 = false;
    bool unsure1 = false;
    const bool up0 = above(g0, unsure0);
    const bool up1 = above(g1, unsure1);
    parity = up0 != up1 ? 1 : 0;
    if (unsure0) {
      unsure[unsure_count++] = p0;
    }
    if (unsure1) {
      unsure[unsure_count++] = p1;
    }
  }
  struct Spot {
    IVec3 at;
    Tri on = Tri::Maybe;
  };
  Spot spot[2];
  int spots = 0;
  const IVec3 from_plane = IVec3(st.frame.origin) - path.a;
  if (line) {
    const Interval at0 = dot(from_plane, path.m);
    const Interval slope = dot(IVec3(st.frame.x), path.m);
    if (slope.lo() > 0.0 || slope.hi() < 0.0) {
      const Interval t = -at0 / slope;
      if (!(t.hi() < st.t0 || t.lo() > st.t1)) {
        const bool inside = t.lo() > st.t0 && t.hi() < st.t1;
        spot[spots++] = {point_at(st, clamp(t, st.t0, st.t1)), inside ? Tri::Yes : Tri::Maybe};
      }
    } else {
      // The edge runs along the plane, as far as the numbers can tell.
      const Interval all = at0 + Interval(st.t0, st.t1) * slope;
      if (!(all.lo() > 0.0 || all.hi() < 0.0)) {
        spot[spots++] = {hull(start_of(st), end_of(st)), Tri::Maybe};
      }
    }
  } else {
    // Along the curve the height above the plane is C + A cos t + B sin t.
    const Interval C = dot(from_plane, path.m);
    const Interval A = Interval(st.a) * dot(IVec3(st.frame.x), path.m);
    const Interval B = Interval(st.b) * dot(IVec3(st.frame.y), path.m);
    const Interval swing = sqrt(sqr(A) + sqr(B));
    if (!(swing.lo() > 0.0)) {
      // The curve lies in a plane parallel to this one: beside it, or in it.
      if (!(C.lo() > 0.0 || C.hi() < 0.0)) {
        return false;
      }
    } else {
      const Interval k = C / swing;
      const Interval rest = Interval(1.0) - sqr(k);
      if (!(rest.hi() < 0.0)) {
        // Where the curve only touches the plane the two places run together and may not exist.
        const bool touching = !(rest.lo() > 0.0);
        const Interval s = sqrt(max(rest, Interval(0.0)));
        const Interval nc = A / swing;
        const Interval ns = B / swing;
        for (const double side : {1.0, -1.0}) {
          const Interval c = -(k * nc) - Interval(side) * s * ns;
```
*… 61 more lines: [src/brep/trim.cpp:56-196](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:56)*
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[above()]] - `calls` [EXTRACTED]
- [[clamp()]] - `calls` [INFERRED]
- [[dot()]] - `calls` [INFERRED]
- [[end_of()]] - `calls` [INFERRED]
- [[hull()]] - `calls` [INFERRED]
- [[odd()]] - `calls` [EXTRACTED]
- [[on_path()]] - `calls` [EXTRACTED]
- [[on_stretch()]] - `calls` [INFERRED]
- [[point_at()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders