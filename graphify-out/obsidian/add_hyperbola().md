---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L512"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# add_hyperbola()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:512](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:512)

```cpp
// With s = tanh(u / 2): cosh u = (1 + s^2) / (1 - s^2) and sinh u = 2 s / (1 - s^2). So the
// curve is the quotient of two polynomials of degree 2 in s, and one piece holds any stretch.
const char* add_hyperbola(const Frame3& f, double a, double b, double s0, double s1,
                          PieceCurve& out) {
  if (!(a > 0.0 && b > 0.0 && std::isfinite(a) && std::isfinite(b))) {
    return "is a hyperbola with an axis that is not a positive number";
  }
  if (!(s0 < s1)) {
    return "has no length on its curve";
  }
  // Towards s = 1 the curve runs off to infinity: there it is no edge of a part.
  if (!(s0 > -1.0 + 1e-6 && s1 < 1.0 - 1e-6)) {
    return "reaches too far out on its hyperbola";
  }
  const Interval p(s0);
  const Interval q(s1);
  const Interval one(1.0);
  const Interval ia(a);
  const Interval ib(b);
  const Interval x[3] = {ia * (one + sqr(p)), ia * (one + p * q), ia * (one + sqr(q))};
  const Interval y[3] = {Interval(2.0) * ib * p, ib * (p + q), Interval(2.0) * ib * q};
  const Interval w[3] = {one - sqr(p), one - p * q, one - sqr(q)};
  add_conic(f, x, y, w, true, out);
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[add_conic()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[pieces_of()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_6