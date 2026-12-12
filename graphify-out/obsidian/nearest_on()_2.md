---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L855"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# nearest_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:855](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:855)

```cpp
Nearest nearest_on(const PieceCurve& c, const Vec3& p, PieceTangent* tangent) {
  Nearest out;
  if (tangent != nullptr) {
    *tangent = PieceTangent{};
  }
  if (c.pieces.empty()) {
    out.distance = Interval(0.0, kInf);
    out.where = kInside | kStart | kEnd;
    return out;
  }
  // Every place that may be the nearest: the two ends, the joints, and where the distance
  // stops changing along a piece.
  enum : std::uint8_t { kAtStart, kAtEnd, kAtJoint, kAtRoot, kAtOther };
  struct Seen {
    Interval distance;
    IVec3 point;
    std::uint32_t piece = 0;
    double lo = 0.0;
    double hi = 0.0;
    std::uint8_t kind = kAtOther;
  };
  thread_local std::vector<Seen> seen;
  thread_local std::vector<Zero> zeros;
  seen.clear();
  const IVec3 ip(p);
  const auto count = static_cast<std::uint32_t>(c.pieces.size());
  const IVec3 start = start_of(c);
  const IVec3 end = end_of(c);
  seen.push_back({norm(ip - start), start, 0, 0.0, 0.0, kAtStart});
  seen.push_back({norm(ip - end), end, count - 1, 1.0, 1.0, kAtEnd});
  double hi = std::min(seen[0].distance.hi(), seen[1].distance.hi());
  for (std::uint32_t index = 0; index < count; ++index) {
    const Piece& piece = c.pieces[index];
    // A piece whose box is farther than a point already found cannot hold the nearest one.
    if (box_lower(piece.box, p) > hi) {
      continue;
    }
    const int n = static_cast<int>(piece.degree);
    const IVec3* xyz = &c.xyz[piece.first];
    const Interval* w = &c.w[piece.first];
    IVec3 d[kTop + 1];
    double least_weight = 1.0;
    for (int j = 0; j <= n; ++j) {
      d[j] = piece.rational ? xyz[j] - w[j] * ip : xyz[j] - ip;
      least_weight = std::min(least_weight, w[j].lo());
    }
    const Interval at_start = piece.rational ? sqr_norm(d[0]) / sqr(w[0]) : sqr_norm(d[0]);
    if (index > 0) {
      const Interval distance = sqrt(at_start);
      seen.push_back({distance, divide(xyz[0], w[0]), index, 0.0, 0.0, kAtJoint});
      hi = std::min(hi, distance.hi());
    }
    Interval h[kMaxPoly + 1];
    const int degree = stationary(piece, xyz, w, ip, d, h);
    // The slope of the squared distance is 2 n h / W^3, and W is nowhere below its least
    // control value.
    const Interval steep =
        Interval(2.0 * n) / (Interval(least_weight) * sqr(Interval(least_weight)));
    double size = 0.0;
    for (int k = 0; k <= degree; ++k) {
      size = std::max({size, std::fabs(h[k].lo()), std::fabs(h[k].hi())});
    }
    if (size < kInf && (steep * Interval(size)).hi() <= 1e-13 * at_start.lo()) {
      // Along the whole piece the distance hardly changes: p sits where every point of it is as
      // near, as on the axis of a circular arc. The piece is one place.
      zeros.assign(1, Zero{0.0, 1.0, false, size});
    } else {
      isolate(h, degree, zeros);
    }
    for (const Zero& z : zeros) {
      Seen place;
      place.piece = index;
      place.lo = z.lo;
      place.hi = z.hi;
      place.kind = z.simple ? kAtRoot : kAtOther;
      place.point = point_at(c, index, Interval(z.lo, z.hi));
      place.distance = norm(ip - place.point);
      if (z.hi - z.lo > 1e-9) {
        // A wide place. Its middle is a point of the curve, which gives the upper end. For the
        // lower end the squared distance is followed from the middle with its steepest slope,
```
*… 41 more lines: [src/brep/bezier.cpp:855-975](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:855)*
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Nearest_7]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[PieceTangent]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[box_lower()]] - `calls` [EXTRACTED]
- [[divide()]] - `calls` [EXTRACTED]
- [[edge()]] - `calls` [INFERRED]
- [[end_of()_2]] - `calls` [EXTRACTED]
- [[isolate()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[point_at()_4]] - `calls` [EXTRACTED]
- [[side_by_nearest()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqr_norm()]] - `calls` [INFERRED]
- [[start_of()_1]] - `calls` [EXTRACTED]
- [[stationary()]] - `calls` [EXTRACTED]
- [[way_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6