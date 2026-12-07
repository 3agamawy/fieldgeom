---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .solve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:139](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:139)

```cpp
  // Every root in [0, 1] of the polynomial with coefficients c, for every choice of the
  // coefficients in their intervals, lies in one of the places appended to `out`.
  void solve(const Interval* c, int n, double t0, double t1) {
    bool above = true;
    bool below = true;
    double bound = 0.0;
    for (int i = 0; i <= n; ++i) {
      above = above && c[i].lo() > 0.0;
      below = below && c[i].hi() < 0.0;
      bound = std::max({bound, std::fabs(c[i].lo()), std::fabs(c[i].hi())});
    }
    if (above || below) {
      return;  // it lies between its coefficients: no root
    }
    if (!(bound < kInf) || n == 0) {
      out_.push_back({t0, t1, false, bound < kInf ? bound : kInf});
      return;
    }
    bool rising = true;
    bool falling = true;
    for (int i = 0; i < n; ++i) {
      const Interval step = c[i + 1] - c[i];
      rising = rising && step.lo() > 0.0;
      falling = falling && step.hi() < 0.0;
    }
    if (rising || falling) {
      one_root(c, n, t0, t1, rising, bound);  // its slope lies between those steps: one sign
      return;
    }
    if (t1 - t0 <= kTiny || --budget_ < 0) {
      out_.push_back({t0, t1, false, bound});
      return;
    }
    // Cut in two, where the polynomial is certainly not zero if such a place is at hand: a root
    // on a cut would be met from both sides and could be proven from neither.
    Interval left[kMaxPoly + 1];
    Interval right[kMaxPoly + 1];
    double cut = 0.5;
    split<Interval, kMaxPoly + 1>(c, n, Interval(cut), left, right);
    for (const double other : {0.375, 0.625}) {
      if (sign_of(left[n]) != 0) {
        break;
      }
      cut = other;
      split<Interval, kMaxPoly + 1>(c, n, Interval(cut), left, right);
    }
    const double middle = t0 + cut * (t1 - t0);  // exact: all three are sums of few powers of two
    solve(left, n, t0, middle);
    solve(right, n, middle, t1);
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-one_root()]] - `calls` [EXTRACTED]
- [[dot-solve()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Isolator]] - `method` [EXTRACTED]
- [[sign_of()]] - `calls` [EXTRACTED]
- [[split()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan