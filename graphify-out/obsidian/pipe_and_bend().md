---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L343"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# pipe_and_bend()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:343](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:343)

```cpp
// A pipe that runs straight on from a bent one of the same size, as the rounded floor of a pocket
// does at its corners. The two touch along the circle where one goes over into the other. They
// also cross, in a curve that runs through the circle's two ends across the bend. It is given in
// two halves, because the surfaces swap sides there. False when they do not lie like that.
bool pipe_and_bend(const Carrier& pipe, const Carrier& bend, const Box3& where,
                   std::vector<Curve>& out) {
  const Vec3 l = to_local(pipe.f, bend.f.origin);
  if (std::fabs(pipe.r - bend.r) > kSame || std::fabs(ring(l) - bend.big) > kSame ||
      std::fabs(dot(pipe.f.z, bend.f.z)) > kSame) {
    return false;
  }
  const Vec3 foot = pipe.f.origin + l.z * pipe.f.z;
  const Vec3 in = unit(bend.f.origin - foot);
  if (std::fabs(dot(in, bend.f.z)) > kSame) return false;
  add_round(CurveKind::Circle, frame_about(foot, pipe.f.z), pipe.r, pipe.r, where, out);
  const double r = pipe.r;
  const double far = 2.0 * std::sqrt(bend.big * r);
  for (const double side : {1.0, -1.0}) {
    Curve k;
    Box3 box{foot, foot};
    for (int n = 16;; n *= 2) {
      if (n > 1024) throw Refused{"an edge cannot be fitted near " + place(foot)};
      Walk w;
      for (int i = 0; i <= n; ++i) {
        const double s = std::sin(0.5 * kTurn * i / n);
        const double c = std::cos(0.5 * kTurn * i / n);
        const double q = std::sqrt(1.0 + s * s);
        w.points.push_back(foot + (side * far * s) * pipe.f.z + (r * s * s) * in +
                           (r * c * q) * bend.f.z);
        w.ways.push_back(unit((side * far * c) * pipe.f.z + (2.0 * r * s * c) * in +
                              (r * (s * c * c / q - s * q)) * bend.f.z));
        box = hull(box, Box3{w.points.back(), w.points.back()});
      }
      if (fit(pipe, bend, w, k)) break;
    }
    const Box3 near = grown(where, 1e-3);
    if (box.lo.x <= near.hi.x && near.lo.x <= box.hi.x && box.lo.y <= near.hi.y &&
        near.lo.y <= box.hi.y && box.lo.z <= near.hi.z && near.lo.z <= box.hi.z) {
      out.push_back(std::move(k));
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Curve_10]] - `references` [EXTRACTED]
- [[add_round()]] - `calls` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[fit()]] - `calls` [EXTRACTED]
- [[frame_about()]] - `calls` [EXTRACTED]
- [[grown()_3]] - `calls` [EXTRACTED]
- [[meet()]] - `calls` [EXTRACTED]
- [[place()_2]] - `calls` [EXTRACTED]
- [[ring()]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]
- [[unit()_3]] - `calls` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20