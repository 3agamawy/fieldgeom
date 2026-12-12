---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# .sampled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:138](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:138)

```cpp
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
      }
      if (g2.hi() < g1.lo()) {
        a = x1;
        continue;
      }
      const double xm = 0.5 * (x1 + x2);
      const Interval gm = s.add(stage, q, m, xm, near);
      if (gm.hi() < g1.lo() && gm.hi() < g2.lo()) {
        a = x1;
        b = x2;
      } else if (g1.hi() < gm.lo()) {
        b = xm;
      } else if (g2.hi() < gm.lo()) {
        a = xm;
      } else {
        break;  // flat between x1 and x2, as far as the numbers can tell
      }
    }
    Least out;
    double hi = kInf;
    for (int i = 0; i < s.n; ++i) {
      if (s.at[i].g.hi() < hi) {
        hi = s.at[i].g.hi();
        out.at = s.at[i].t;
      }
    }
    const Interval one(1.0);
    const Interval reach = sqrt(sqr(m.x) + sqr(m.y) + sqr(m.z));
    double lo = kInf;
    for (int i = 0; i + 1 < s.n; ++i) {
      const Interval ga = s.at[i].g;
      const Interval gb = s.at[i + 1].g;
      const Interval w = Interval(s.at[i + 1].t) - Interval(s.at[i].t);
      const bool left = i >= 1;
      const bool right = i + 2 < s.n;
      Interval before;  // the slope of the chord before the gap
      Interval after;   // the slope of the chord after it
      if (left) {
        before = (ga - s.at[i - 1].g) / (Interval(s.at[i].t) - Interval(s.at[i - 1].t));
      }
      if (right) {
        after = (s.at[i + 2].g - gb) / (Interval(s.at[i + 2].t) - Interval(s.at[i + 1].t));
      }
      double piece = 0.0;
      if (left && right) {
        // Both chords bound g in the gap. So does any mean of the two, which is a line, and a
        // line is least at an end of the gap. The weights are chosen to make it flat.
        const double steep = after.mid() - before.mid();
        const double share = steep > 0.0 ? std::clamp(after.mid() / steep, 0.0, 1.0) : 0.5;
        const Interval wa(share);
        const Interval wb = one - wa;
        piece = min(wa * ga + wb * (gb - after * w), wa * (ga + before * w) + wb * gb).lo();
      } else if (left) {
        piece = min(ga, ga + before * w).lo();
      } else if (right) {
        piece = min(gb - after * w, gb).lo();
      } else {
        // Two samples only: the distance changes by at most the length of the move.
```
*… 7 more lines: [src/sweep/sweep.cpp:132-218](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:132)*
<!-- context:end -->

## Connections
- [[dot-eval()_10]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Least]] - `references` [EXTRACTED]
- [[LinearMoveSweep]] - `method` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_4