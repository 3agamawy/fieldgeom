---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# brute_nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:89](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:89)

```cpp
// The nearest point of the stretch from t0 over span, by sampling and then zooming in on every
// sample that is lower than its neighbours. An ellipse can have two valleys whose floors differ
// by less than the samples can tell, so each one is followed to its floor.
Brute brute_nearest(const Stretch& st, double t0, double span, const Vec3& p, int n = 4000) {
  const auto f = [&](double t) { return norm(at(st, t) - p); };
  const double step = span / n;
  std::vector<double> d(static_cast<std::size_t>(n) + 1);
  for (int i = 0; i <= n; ++i) {
    d[static_cast<std::size_t>(i)] = f(t0 + step * i);
  }
  Brute best{d[0], t0};
  for (int i = 0; i <= n; ++i) {
    const auto k = static_cast<std::size_t>(i);
    if ((i > 0 && d[k - 1] < d[k]) || (i < n && d[k + 1] < d[k])) {
      continue;
    }
    Brute local{d[k], t0 + step * i};
    double reach = step;
    for (int round = 0; round < 8; ++round) {
      const double lo = std::max(t0, local.t - reach);
      const double hi = std::min(t0 + span, local.t + reach);
      for (int j = 0; j <= 200; ++j) {
        const double t = lo + (hi - lo) * j / 200;
        if (const double dj = f(t); dj < local.distance) {
          local = {dj, t};
        }
      }
      reach *= 0.02;
    }
    if (local.distance < best.distance) {
      best = local;
    }
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[Brute]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at()_1]] - `calls` [EXTRACTED]
- [[expect_nearest()]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity