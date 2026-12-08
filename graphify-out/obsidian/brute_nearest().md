---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 141"
location: "L272"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# brute_nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:272](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:272)

```cpp
// The nearest point of the stretch: every dense sample that is lower than its neighbours is
// followed to the floor of its valley. Each smooth part is searched on its own: at a corner
// between two parts the distance can have a valley on either side, and a search across the
// corner would settle in one of them and miss the other.
Brute brute_nearest(const Ref& r, const Vec3& p) {
  std::vector<double> d(r.pts.size());
  for (std::size_t i = 0; i < d.size(); ++i) {
    d[i] = norm(r.pts[i] - p);
  }
  const auto f = [&](double t) { return norm(r.at(t) - p); };
  Brute best{d[0], r.ts[0]};
  for (std::size_t part = 0; part + 1 < r.first.size(); ++part) {
    const std::size_t from = r.first[part];
    const std::size_t to = r.first[part + 1] - 1;
    for (std::size_t i = from; i <= to; ++i) {
      if ((i > from && d[i - 1] < d[i]) || (i < to && d[i + 1] < d[i])) {
        continue;
      }
      double lo = r.ts[i > from ? i - 1 : from];
      double hi = r.ts[i < to ? i + 1 : to];
      for (int k = 0; k < 70; ++k) {
        const double m1 = lo + (hi - lo) / 3;
        const double m2 = hi - (hi - lo) / 3;
        if (f(m1) <= f(m2)) {
          hi = m2;
        } else {
          lo = m1;
        }
      }
      Brute local{f(0.5 * (lo + hi)), 0.5 * (lo + hi)};
      if (d[i] < local.distance) {
        local = {d[i], r.ts[i]};
      }
      if (local.distance < best.distance) {
        best = local;
      }
    }
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[Brute_1]] - `references` [EXTRACTED]
- [[Ref]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[norm()_4]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_141