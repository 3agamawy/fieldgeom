---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L224"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .one_root()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:224](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:224)

```cpp
  void one_root(const Interval* c, int n, double t0, double t1, bool rising, double bound) {
    double mid[kMaxPoly + 1];
    for (int i = 0; i <= n; ++i) {
      mid[i] = c[i].mid();
    }
    const double s = locate(mid, n, rising);
    const auto before = [&](const Interval& v) { return rising ? v.hi() < 0.0 : v.lo() > 0.0; };
    const auto after = [&](const Interval& v) { return rising ? v.lo() > 0.0 : v.hi() < 0.0; };
    // The smallest step to either side at which the sign is certain. The root is between them.
    double a = 0.0;
    double b = 1.0;
    bool a_sure = before(c[0]);
    bool b_sure = after(c[n]);
    bool a_done = false;
    bool b_done = false;
    for (double step = 0x1p-50; step < 1.0 && !(a_done && b_done); step *= 16.0) {
      if (!a_done) {
        const double x = s - step;
        if (!(x > 0.0)) {
          a_done = true;
        } else if (before(value(c, n, x))) {
          a = x;
          a_sure = a_done = true;
        }
      }
      if (!b_done) {
        const double x = s + step;
        if (!(x < 1.0)) {
          b_done = true;
        } else if (after(value(c, n, x))) {
          b = x;
          b_sure = b_done = true;
        }
      }
    }
    const Interval width(t1 - t0);
    Zero z;
    z.lo = std::clamp((Interval(t0) + Interval(a) * width).lo(), t0, t1);
    z.hi = std::clamp((Interval(t0) + Interval(b) * width).hi(), t0, t1);
    z.simple = a_sure && b_sure;
    z.bound = bound;
    out_.push_back(z);
  }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-locate()]] - `calls` [EXTRACTED]
- [[dot-solve()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Isolator]] - `method` [EXTRACTED]
- [[value()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan