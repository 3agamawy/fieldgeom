---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# multiply()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:49)

```cpp
// The product of two polynomials, of degree m and n, as one of degree m + n.
void multiply(const Interval* f, int m, const Interval* g, int n, Interval* out) {
  for (int k = 0; k <= m + n; ++k) {
    Interval sum(0.0);
    for (int i = std::max(0, k - n); i <= std::min(m, k); ++i) {
      sum += Interval(kPascal.c[m][i] * kPascal.c[n][k - i]) * (f[i] * g[k - i]);
    }
    out[k] = sum / Interval(kPascal.c[m + n][k]);
  }
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[dot()_4]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [EXTRACTED]
- [[stationary()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6