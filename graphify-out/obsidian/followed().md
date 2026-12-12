---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L385"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# followed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:385](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:385)

```cpp
// Every curve in which the two meet inside the box. Places to start from are found on a net of
// lines and circles of the rounder surface.
void followed(const Carrier& a, const Carrier& b, const Box3& box, std::vector<Curve>& out) {
  const Vec3 middle = 0.5 * (box.lo + box.hi);
  const Carrier& on = roundness(a, middle) < roundness(b, middle) ? a : b;
  const Carrier& other = &on == &a ? b : a;
  const Box3 where = grown(box, 1e-3 + 1e-3 * norm(size_of(box)));
  std::vector<Curve> net;
  const auto circle = [&](const Vec3& centre, const Vec3& z, double r) {
    if (r > 1e-6) add_round(CurveKind::Circle, frame_about(centre, z), r, r, where, net);
  };
  const Frame3& f = on.f;
  double low = kFar;
  double high = -kFar;
  for (int i = 0; i < 8; ++i) {
    const Vec3 p{(i & 1) != 0 ? where.hi.x : where.lo.x, (i & 2) != 0 ? where.hi.y : where.lo.y,
                 (i & 4) != 0 ? where.hi.z : where.lo.z};
    low = std::min(low, dot(p - f.origin, f.z));
    high = std::max(high, dot(p - f.origin, f.z));
  }
  for (int i = 0; i < 96; ++i) {
    const double t = kTurn * (i + 0.3711) / 96.0;
    const double u = (i + 0.4173) / 96.0;
    const Vec3 side = std::cos(t) * f.x + std::sin(t) * f.y;
    const double h = low + u * (high - low);
    switch (on.kind) {
      case SurfaceKind::Cylinder:
        add_line(f.origin + on.r * side, f.z, where, net);
        circle(f.origin + h * f.z, f.z, on.r);
        break;
      case SurfaceKind::Cone:
        add_line(f.origin - (on.r / on.k) * f.z, f.z + on.k * side, where, net, 0.0);
        circle(f.origin + h * f.z, f.z, on.r + on.k * h);
        break;
      case SurfaceKind::Sphere: {
        const double up = on.r * (2.0 * u - 1.0);
        circle(f.origin, side, on.r);
        circle(f.origin + up * f.z, f.z, std::sqrt(on.r * on.r - up * up));
        break;
      }
      case SurfaceKind::Torus:
        circle(f.origin + on.big * side, cross(f.z, side), on.r);
        circle(f.origin + on.r * std::sin(t) * f.z, f.z, on.big + on.r * std::cos(t));
        break;
      default:
        break;  // two planes never come here
    }
  }
  std::vector<Vec3> seeds;
  std::vector<Split> hits;
  for (const Curve& k : net) {
    hits.clear();
    crossings(k, k.lo, k.hi, other, hits);
    for (const Split& s : hits) {
      const Vec3 p = k.at(s.t);
      if (s.slope > 1e-3 && holds(where, p)) seeds.push_back(p);
    }
  }
  std::vector<char> done(seeds.size(), 0);
  for (std::size_t i = 0; i < seeds.size(); ++i) {
    if (done[i] != 0) continue;
    Curve k;
    Walk w;
    double share = 0.32;
    for (;; share *= 0.5) {
      if (share < 0.004) throw Refused{"an edge cannot be fitted near " + place(seeds[i])};
      w = follow(a, b, seeds[i], 1.0, share, where);
      if (!w.closed) {
        Walk back = follow(a, b, seeds[i], -1.0, share, where);
        for (Vec3& t : back.ways) t = -t;
        std::reverse(back.points.begin(), back.points.end());
        std::reverse(back.ways.begin(), back.ways.end());
        back.points.insert(back.points.end(), w.points.begin() + 1, w.points.end());
        back.ways.insert(back.ways.end(), w.ways.begin() + 1, w.ways.end());
        w = std::move(back);
      }
      if (fit(a, b, w, k)) break;
    }
    for (std::size_t j = i; j < seeds.size(); ++j) {
      for (std::size_t n = 1; n < w.points.size() && done[j] == 0; ++n) {
```
*… 11 more lines: [src/boundary/curves.cpp:383-473](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:383)*
<!-- context:end -->

## Connections
- [[dot-at()_1]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Curve_9]] - `references` [EXTRACTED]
- [[add_line()]] - `calls` [EXTRACTED]
- [[add_round()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[crossings()]] - `calls` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[fit()]] - `calls` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[frame_about()]] - `calls` [EXTRACTED]
- [[grown()_1]] - `calls` [EXTRACTED]
- [[holds()]] - `calls` [EXTRACTED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[place()_2]] - `calls` [EXTRACTED]
- [[roundness()]] - `calls` [EXTRACTED]
- [[size_of()]] - `calls` [EXTRACTED]
- [[to_chord()]] - `calls` [EXTRACTED]
- [[vector_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20