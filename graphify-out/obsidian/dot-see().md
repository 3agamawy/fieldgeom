---
source_file: "src/mesh/elements.h"
type: "code"
community: "Community 28"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .see()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Elements::see` · in [[elements.h]] · [src/mesh/elements.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.h:55)

```cpp
  Seen see(std::uint32_t e, const Vec3& from) const;
```

Defined at [src/mesh/elements.cpp:145](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.cpp:145):

```cpp
Seen Elements::see(std::uint32_t index, const Vec3& from) const {
  const Element& e = list_[index];
  const Place& place = places_[e.place];
  Seen out;
  if (e.kind == Element::Kind::Blob) {
    const compile::LeafSample s = compile::leaf_eval(program_, place.leaf, from);
    const double level = place.level * place.stretch;
    const double lo = s.lower_ok ? s.value.lo() - level : -kInf;
    const double hi = s.upper_ok ? s.value.hi() - level : kInf;
    out.distance = lo > 0.0 ? lo : hi < 0.0 ? -hi : 0.0;
    out.normal = e.flipped ? -s.gradient : s.gradient;
    out.toward = lo > 0.0 ? -s.gradient : s.gradient;
    out.point = from + out.distance * out.toward;
    out.radius = kInf;
    return out;
  }

  const Vec3 p{
      place.m[0][0] * from.x + place.m[0][1] * from.y + place.m[0][2] * from.z + place.c.x,
      place.m[1][0] * from.x + place.m[1][1] * from.y + place.m[1][2] * from.z + place.c.y,
      place.m[2][0] * from.x + place.m[2][1] * from.y + place.m[2][2] * from.z + place.c.z};
  Vec3 q;  // the nearest point of the element, and its normal, in the leaf's own frame
  Vec3 n;
  double radius = kInf;
  if (e.kind == Element::Kind::Plane) {
    n = {e.v[0], e.v[1], e.v[2]};
    q = p - (dot(n, p) - e.v[3]) * n;
  } else if (e.kind == Element::Kind::BoxPart) {
    const int axes = std::abs(e.side[0]) + std::abs(e.side[1]) + std::abs(e.side[2]);
    const double grow = place.level;
    double length = 0.0;
    Vec3 past;  // how far past the box, along the axes the part faces
    for (int a = 0; a < 3; ++a) {
      const double half = e.v[a] + std::min(grow, 0.0);
      if (e.side[a] == 0) {
        at(q, a) = std::clamp(at(p, a), -std::abs(half), std::abs(half));
      } else {
        at(past, a) = std::max(e.side[a] * at(p, a) - e.v[a], 0.0);
        length += at(past, a) * at(past, a);
      }
    }
    length = std::sqrt(length);
    for (int a = 0; a < 3; ++a) {
      if (e.side[a] == 0) continue;
      const double share = axes == 1      ? 1.0
                           : length > 0.0 ? at(past, a) / length
                                          : 1.0 / std::sqrt(axes);
      at(q, a) = e.side[a] * (e.v[a] + grow * share);
      at(n, a) = e.side[a] * share;
    }
    if (axes > 1) radius = grow;
  } else {
    const double rho = hypot2(p.x, p.y);
    const double cx = rho > 0.0 ? p.x / rho : 1.0;
    const double cy = rho > 0.0 ? p.y / rho : 0.0;
    double r = 0.0;
    double z = 0.0;
    double nr = 0.0;
    double nz = 0.0;
    if (e.kind == Element::Kind::Segment) {
      const double dr = e.v[2] - e.v[0];
      const double dz = e.v[3] - e.v[1];
      const double l2 = dr * dr + dz * dz;
      const double t =
          l2 > 0.0 ? std::clamp(((rho - e.v[0]) * dr + (p.z - e.v[1]) * dz) / l2, 0.0, 1.0) : 0.0;
      r = e.v[0] + t * dr;
      z = e.v[1] + t * dz;
      nr = e.v[4];
      nz = e.v[5];
      if (nr != 0.0) radius = std::abs(r / nr);
    } else {
      double dr = rho - e.v[0];
      double dz = p.z - e.v[1];
      if (e.side[0] * dr < 0.0) dr = 0.0;
      if (e.side[1] * dz < 0.0) dz = 0.0;
      const double l = hypot2(dr, dz);
      nr = l > 0.0 ? dr / l : e.side[1] != 0 ? 0.0 : 1.0;
      nz = l > 0.0 ? dz / l : e.side[1];
      r = e.v[0] + e.v[2] * nr;
      z = e.v[1] + e.v[2] * nz;
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Elements]] - `method` [EXTRACTED]
- [[Seen_4]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at()_2]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[elements.cpp]] - `contains` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[uint32_t_40]] - `references` [EXTRACTED]
- [[unit()_7]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28