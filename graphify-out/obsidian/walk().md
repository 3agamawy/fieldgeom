---
source_file: "tests/ray_test.cpp"
type: "code"
community: "Community 315"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_315
---

# walk()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ray_test.cpp]] · [tests/ray_test.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/ray_test.cpp:73)

```cpp
// The first place along the ray where the formula is negative, or -1.
double walk(const Formula& f, const Vec3& o, const Vec3& d, double far, double& least) {
  constexpr double kStep = 0.002;
  least = f(o);
  for (double t = kStep; t <= far; t += kStep) {
    const double v = f(o + t * d);
    least = std::min(least, v);
    if (v >= 0.0) continue;
    double lo = t - kStep;
    double hi = t;
    for (int k = 0; k < 60; ++k) {
      const double mid = 0.5 * (lo + hi);
      (f(o + mid * d) < 0.0 ? hi : lo) = mid;
    }
    return hi;
  }
  return -1.0;
}
```
<!-- context:end -->

## Connections
- [[Formula_10]] - `references` [EXTRACTED]
- [[TEST()_19]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[ray_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_315