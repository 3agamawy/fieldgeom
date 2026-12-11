---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 322"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# Isolator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:133)

```cpp
class Isolator {
 public:
  explicit Isolator(std::vector<Zero>& out) : out_(out) {}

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

 private:
  // The root of a polynomial that rises or falls all the way, found on the middles of its
  // coefficients. Newton's steps, and halving whenever a step leaves the part known to hold it.
  static double locate(const double* c, int n, bool rising) {
    double lo = 0.0;
    double hi = 1.0;
    double x = 0.5;
    if ((c[0] < 0.0) != (c[n] < 0.0) && c[0] != c[n]) {
      x = std::clamp(c[0] / (c[0] - c[n]), 0.0, 1.0);
    }
    double b[kMaxPoly + 1];
    for (int round = 0; round < 80; ++round) {
      std::copy(c, c + n + 1, b);
      for (int r = 1; r < n; ++r) {
        for (int i = 0; i + r <= n; ++i) {
          b[i] = (1.0 - x) * b[i] + x * b[i + 1];
        }
      }
      const double v = (1.0 - x) * b[0] + x * b[1];
      const double slope = n * (b[1] - b[0]);
      if (v == 0.0) {
        return x;
      }
      ((v < 0.0) == rising ? lo : hi) = x;
      double next = slope != 0.0 ? x - v / slope : 0.5 * (lo + hi);
```
*… 58 more lines: [src/brep/bezier.cpp:133-270](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:133)*
<!-- context:end -->

## Connections
- [[dot-Isolator()]] - `method` [EXTRACTED]
- [[dot-locate()]] - `method` [EXTRACTED]
- [[dot-one_root()]] - `method` [EXTRACTED]
- [[dot-solve()]] - `method` [EXTRACTED]
- [[Zero]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[budget__4]] - `defines` [EXTRACTED]
- [[vector_106]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322