---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 322"
location: "L556"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_322
---

# add_ellipse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:556](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:556)

```cpp
// The part of the unit circle between the unit vectors p and q, less than half a turn apart, is
// the quotient with the middle control point (p + q) / 2c and the weights 1, c, 1, where c is the
// cosine of half the angle between them.
const char* add_ellipse(const Stretch& st, PieceCurve& out) {
  if (!(st.a > 0.0 && st.b > 0.0 && std::isfinite(st.a) && std::isfinite(st.b))) {
    return "is an ellipse with an axis that is not a positive number";
  }
  struct Way {
    Interval c, s;
  };
  const auto unit = [](const Interval& c, const Interval& s) {
    const Interval len = sqrt(sqr(c) + sqr(s));
    return Way{c / len, s / len};
  };
  const auto quarter_on = [](const Way& a) { return Way{-a.s, a.c}; };
  // The way halfway between two that are less than half a turn apart. When they are almost
  // opposite, a quarter turn on from the first: that lies between them as well.
  const auto between = [&](const Way& a, const Way& b) {
    const Interval c = a.c + b.c;
    const Interval s = a.s + b.s;
    return (sqr(c) + sqr(s)).lo() > 1e-6 ? unit(c, s) : quarter_on(a);
  };
  // The ways where the pieces meet, at most a quarter turn apart, give or take the rounding. Which
  // of the cases it is comes from the stretch itself, so no angle is ever compared with a limit.
  const Way first = unit(Interval(st.d0.c), Interval(st.d0.s));
  const Way last = unit(Interval(st.d1.c), Interval(st.d1.s));
  Way at[5];
  int count = 0;
  at[count++] = first;
  switch (st.sweep) {
    case Sweep::Full:
      at[count++] = quarter_on(at[0]);
      at[count++] = quarter_on(at[1]);
      at[count++] = quarter_on(at[2]);
      at[count++] = first;
      break;
    case Sweep::Half:
      at[count++] = quarter_on(first);
      at[count++] = last;
      break;
    case Sweep::Minor:
      at[count++] = between(first, last);
      at[count++] = last;
      break;
    case Sweep::Major: {
      // The middle of the long way round is opposite the middle of the short one.
      const Interval c = -(first.c + last.c);
      const Interval s = -(first.s + last.s);
      const Way middle = (sqr(c) + sqr(s)).lo() > 1e-6 ? unit(c, s) : quarter_on(first);
      at[count++] = between(first, middle);
      at[count++] = middle;
      at[count++] = between(middle, last);
      at[count++] = last;
      break;
    }
  }
  const Interval half(0.5);
  const Interval one(1.0);
  const Interval a(st.a);
  const Interval b(st.b);
  const Undo undo(out);
  for (int i = 0; i + 1 < count; ++i) {
    const Way& p = at[i];
    const Way& q = at[i + 1];
    const Interval c = sqrt(half * (one + p.c * q.c + p.s * q.s));
    if (!(c.lo() > 0.25)) {  // more than five twelfths of a turn: the numbers are no stretch
      return undo("is an ellipse whose ends could not be read");
    }
    const Interval x[3] = {a * p.c, a * (half * (p.c + q.c) / c), a * q.c};
    const Interval y[3] = {b * p.s, b * (half * (p.s + q.s) / c), b * q.s};
    const Interval w[3] = {one, c, one};
    add_conic(st.frame, x, y, w, true, out);
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-undo()]] - `calls` [INFERRED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[add_conic()]] - `calls` [EXTRACTED]
- [[apex_side()]] - `calls` [INFERRED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[chain_of()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_322