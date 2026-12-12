---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L281"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# stationary()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:281](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:281)

```cpp
// The polynomial that is zero where the distance from p to the piece stops changing. With D the
// control points minus p times their weights, and W the weights: the squared distance is
// D.D / W^2, and its slope is 2 n h / W^3 with h = W (D.E) - V (D.D), where E and V are the steps
// between neighbouring control points of D and of W. Returns the degree of h.
int stationary(const Piece& piece, const IVec3* xyz, const Interval* w, const IVec3& p,
               const IVec3* d, Interval* h) {
  const int n = static_cast<int>(piece.degree);
  IVec3 step[kTop];
  if (!piece.rational) {
    for (int i = 0; i < n; ++i) {
      step[i] = xyz[i + 1] - xyz[i];
    }
    multiply(d, n, step, n - 1, h);
    return 2 * n - 1;
  }
  Interval weight_step[kTop];
  for (int i = 0; i < n; ++i) {
    weight_step[i] = w[i + 1] - w[i];
    step[i] = (xyz[i + 1] - xyz[i]) - weight_step[i] * p;
  }
  Interval along[2 * kTop];
  Interval squared[2 * kTop + 1];
  Interval first[kMaxPoly + 1];
  Interval second[kMaxPoly + 1];
  multiply(d, n, step, n - 1, along);
  multiply(d, n, d, n, squared);
  multiply(w, n, along, 2 * n - 1, first);
  multiply(weight_step, n - 1, squared, 2 * n, second);
  for (int k = 0; k <= 3 * n - 1; ++k) {
    h[k] = first[k] - second[k];
  }
  return 3 * n - 1;
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Piece_14]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[multiply()]] - `calls` [EXTRACTED]
- [[nearest_on()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6