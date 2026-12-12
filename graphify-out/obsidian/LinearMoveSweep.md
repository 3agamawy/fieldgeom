---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# LinearMoveSweep

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:74)

```cpp
class LinearMoveSweep final : public SweepMethod {
 public:
  Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    Interval r;
    double at = 0.0;
    if (zero(m.z) && level(q, m, r, at)) {
      return {stage_distance(stage, r, q.z), at};
    }
    return sampled(stage, q, m);
  }

  Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    Interval r;
    double at = 0.0;
    if (zero(m.z) && level(q, m, r, at)) {
      return stage_distance(stage, r, q.z);
    }
    // Below: the stage at every place of the move at once. Above: the stage at three places,
    // each of which is a place the tool does take.
    const double lo = along_move(stage, q, m, Interval(0.0, 1.0)).lo();
    double hi = kInf;
    for (const double t : {0.0, 0.5, 1.0}) {
      hi = std::min(hi, along_move(stage, q, m, Interval(t)).hi());
    }
    return {lo, hi};
  }

  DistanceClass distance_class() const override {
    return {DistanceKind::Exact, DistanceKind::LowerBound, 1.0, true};
  }

 private:
  struct Sample {
    double t = 0.0;
    Interval g;
  };
  static constexpr int kMost = 160;

  struct Samples {
    Sample at[kMost];
    int n = 0;
    // The sample at t, taken now if none is within `near` of it. Kept in the order of t. Two
    // samples a rounding apart would give a chord of any slope: the search below comes back to
    // the places it has been, and must find them.
    Interval add(const Stage& stage, const IVec3& q, const IVec3& m, double t, double near) {
      int i = 0;
      while (i < n && at[i].t < t) ++i;
      if (i < n && at[i].t - t <= near) return at[i].g;
      if (i > 0 && t - at[i - 1].t <= near) return at[i - 1].g;
      const Interval g = along_move(stage, q, m, Interval(t));
      if (n == kMost) return g;
      for (int k = n; k > i; --k) at[k] = at[k - 1];
      at[i] = {t, g};
      ++n;
      return g;
    }
  };

  // Any other straight move. The distance is a convex function g of t. Samples are taken where
  // the least must be: of two samples, the certainly greater one has the least on the other side
  // of it. Then, between two neighbouring samples, g is nowhere below the chord through the two
  // samples before them, continued, nor below the chord through the two after them. The least of
  // those bounds over every gap is a lower end, and the smallest sample an upper end. Both hold
  // whatever the samples were.
  static Least sampled(const Stage& stage, const IVec3& q, const IVec3& m) {
    Samples s;
    double a = 0.0;
    double b = 1.0;
    s.add(stage, q, m, a, 0.0);
    s.add(stage, q, m, b, 0.0);
    for (int round = 0; round < 44 && b - a > 1e-10; ++round) {
      const double x1 = a + 0.381966011250105 * (b - a);
      const double x2 = a + 0.618033988749895 * (b - a);
      if (!(a < x1 && x1 < x2 && x2 < b)) break;
      const double near = 0.02 * (b - a);
      const Interval g1 = s.add(stage, q, m, x1, near);
      const Interval g2 = s.add(stage, q, m, x2, near);
      if (g1.hi() < g2.lo()) {
        b = x2;
        continue;
```
*… 66 more lines: [src/sweep/sweep.cpp:74-219](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:74)*
<!-- context:end -->

## Connections
- [[dot-distance_class()_1]] - `method` [EXTRACTED]
- [[dot-eval()_10]] - `method` [EXTRACTED]
- [[dot-range()_9]] - `method` [EXTRACTED]
- [[dot-sampled()]] - `method` [EXTRACTED]
- [[Sample_3]] - `contains` [EXTRACTED]
- [[Samples]] - `contains` [EXTRACTED]
- [[SweepMethod]] - `inherits` [EXTRACTED]
- [[kMost_3]] - `defines` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4