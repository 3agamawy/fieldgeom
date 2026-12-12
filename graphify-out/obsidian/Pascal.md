---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# Pascal

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:23)

```cpp
// Binomial coefficients. Whole numbers below 2^53, so exact.
struct Pascal {
  double c[kMaxPoly + 2][kMaxPoly + 2];
  constexpr Pascal() : c{} {
    for (int n = 0; n <= kMaxPoly + 1; ++n) {
      c[n][0] = 1.0;
      for (int k = 1; k <= n; ++k) {
        c[n][k] = c[n - 1][k - 1] + (k < n ? c[n - 1][k] : 0.0);
      }
    }
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Pascal()]] - `method` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[c_12]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6