---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L732"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# short_arc()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:732](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:732)

```cpp
// How far off a segment is: the distance to it is a convex function, so no point of the part is
// farther from it than a control point. And every point of the segment is the foot of one of the
// part's points, because the part runs from one end to the other.
//
// How far off an arc of radius R is: with e = |P - centre|^2 - R^2 and h the height over the
// arc's plane, the distance from P to the axis is the root of R^2 + e - h^2. Both e and h are
// quotients of polynomials in Bernstein form. The part and the arc cover each other because the
// part never turns back: it runs within 45 degrees of the chord and the arc within 30, which
// leaves less than a right angle between the two.
ShortArc short_arc(const PieceCurve& c, std::uint32_t index, double t0, double t1, double enough) {
  const Piece& piece = c.pieces[index];
  const int n = static_cast<int>(piece.degree);
  IVec3 x[kTop + 1];
  Interval w[kTop + 1];
  restricted(&c.xyz[piece.first], n, t0, t1, x);
  restricted(&c.w[piece.first], n, t0, t1, w);
  ShortArc o;
  o.off = kInf;
  IVec3 all = divide(x[0], w[0]);
  for (int i = 1; i <= n; ++i) {
    all = hull(all, divide(x[i], w[i]));
  }
  o.box = all.box();
  o.from = divide(x[0], w[0]).mid();
  o.to = divide(x[n], w[n]).mid();
  const Vec3 chord = o.to - o.from;
  const double len = norm(chord);
  const double least = hull_of(w, n).lo();
  if (!(len > 1e-9) || !std::isfinite(len) || !(least > 0.0)) {
    return o;
  }
  // From here on relative to `from`, times the weight.
  IVec3 step[kTop + 1];
  Interval weight_step[kTop + 1];
  for (int i = 0; i <= n; ++i) {
    x[i] = x[i] - w[i] * IVec3(o.from);
  }
  for (int i = 0; i < n; ++i) {
    step[i] = x[i + 1] - x[i];
    weight_step[i] = w[i + 1] - w[i];
  }
  const IVec3 way =
      hull_of(w, n) * hull_of(step, n - 1) - hull_of(weight_step, n - 1) * hull_of(x, n);
  const IVec3 u(chord / len);
  const double ahead = dot(way, u).lo();
  o.turn = ahead > 0.0 ? norm(cross(way, u)).hi() / ahead : kInf;  // the tangent: never too small
  if (!(o.turn <= 1.0)) {
    return o;
  }
  double off = 0.0;
  for (int i = 0; i <= n; ++i) {
    const IVec3 at = divide(x[i], w[i]);
    const double s = std::clamp(dot(at.mid(), chord) / len, 0.0, len);
    off = std::max(off, norm(at - Interval(s) * u).hi());
  }
  if (off <= enough) {
    o.off = off;
    return o;
  }
  // The circle through the two ends and the middle.
  IVec3 left[kTop + 1];
  IVec3 right[kTop + 1];
  Interval weight_left[kTop + 1];
  Interval weight_right[kTop + 1];
  split<IVec3, kTop + 1>(x, n, Interval(0.5), left, right);
  split<Interval, kTop + 1>(w, n, Interval(0.5), weight_left, weight_right);
  const Vec3 middle = divide(left[n], weight_left[n]).mid();
  const Vec3 up = cross(middle, chord);
  const double size = norm(up);
  if (!(size > 0.0)) {
    return o;
  }
  const Vec3 centre = (dot(middle, middle) * cross(chord, up) + len * len * cross(up, middle)) /
                      (2.0 * size * size);
  o.axis = up / size;
  o.centre = o.from + centre;
  o.radius = norm(centre);
  if (!(o.radius >= len) || !std::isfinite(o.radius)) {
    return o;
  }
```
*… 18 more lines: [src/brep/bezier.cpp:723-820](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:723)*
<!-- context:end -->

## Connections
- [[dot-box()_3]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[ShortArc]] - `references` [EXTRACTED]
- [[TEST()_19]] - `calls` [INFERRED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[chain_of()]] - `calls` [INFERRED]
- [[cross()_3]] - `calls` [INFERRED]
- [[divide()]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[hull_of()]] - `calls` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[multiply()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[restricted()]] - `calls` [EXTRACTED]
- [[split()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[uint32_t_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6