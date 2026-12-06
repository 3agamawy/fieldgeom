---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L536"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# add_parabola()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:536](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:536)

```cpp
const char* add_parabola(const Frame3& f, double focal, double u0, double u1, PieceCurve& out) {
  if (!(focal > 0.0 && std::isfinite(focal))) {
    return "is a parabola with a focal distance that is not a positive number";
  }
  if (!(u0 < u1) || !std::isfinite(u0) || !std::isfinite(u1)) {
    return "has no length on its curve";
  }
  const Interval p(u0);
  const Interval q(u1);
  const Interval k(focal);
  const Interval x[3] = {k * sqr(p), k * p * q, k * sqr(q)};
  const Interval y[3] = {Interval(2.0) * k * p, k * (p + q), Interval(2.0) * k * q};
  const Interval w[3] = {Interval(1.0), Interval(1.0), Interval(1.0)};
  add_conic(f, x, y, w, false, out);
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