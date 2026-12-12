---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# quadratic()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spans.cpp]] · [src/view/spans.cpp:87](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp:87)

```cpp
// Where A t^2 + 2 B t + C <= 0. `size`: what the coefficients are compared with.
Set quadratic(double A, double B, double C, double size) {
  Set s;
  if (std::abs(A) <= 1e-12 * size) {
    // A line: 2 B t + C <= 0.
    if (std::abs(B) <= 1e-12 * size) {
      s = C <= 0.0 ? all() : Set{};
      s.sure = std::abs(C) > kClose * size;
      return s;
    }
    const double root = -C / (2.0 * B);
    B > 0.0 ? s.add(-kInf, root) : s.add(root, kInf);
    s.sure = std::abs(A) == 0.0;
    return s;
  }
  const double disc = B * B - A * C;
  const bool close = std::abs(disc) <= kClose * (B * B + std::abs(A * C));
  if (disc < 0.0) {
    s = A > 0.0 ? Set{} : all();
    s.sure = !close;
    return s;
  }
  const double r = std::sqrt(disc);
  const double t0 = std::min((-B - r) / A, (-B + r) / A);
  const double t1 = std::max((-B - r) / A, (-B + r) / A);
  if (A > 0.0) {
    s.add(t0, t1);
  } else {
    s.add(-kInf, t0);
    s.add(t1, kInf);
  }
  s.sure = !close;
  return s;
}
```
<!-- context:end -->

## Connections
- [[Set]] - `references` [EXTRACTED]
- [[piece_spans()]] - `calls` [EXTRACTED]
- [[spans.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249