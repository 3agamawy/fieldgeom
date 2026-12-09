---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 284"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# Basis

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::patch::Basis` · in [[patch_math.h]] · [src/brep/patch_math.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:44)

```cpp
// The weights of the control points of a polynomial of degree n at t: for its value and its first
// two derivatives.
struct Basis {
  double b[3][kMaxSurfaceDegree + 1];

  Basis(int n, double t) {
    const double s = 1.0 - t;
    double low[kMaxSurfaceDegree + 2] = {1.0};  // of degree n - 2, n - 1, n, one after the other
    double two[kMaxSurfaceDegree + 2] = {};
    double one[kMaxSurfaceDegree + 2] = {};
    if (n >= 2) {
      two[0] = 1.0;
    }
    if (n >= 1) {
      one[0] = 1.0;
    }
    for (int k = 1; k <= n; ++k) {
      low[k] = t * low[k - 1];
      for (int i = k - 1; i > 0; --i) {
        low[i] = s * low[i] + t * low[i - 1];
      }
      low[0] *= s;
      if (k == n - 2) {
        std::copy(low, low + k + 1, two);
      }
      if (k == n - 1) {
        std::copy(low, low + k + 1, one);
      }
    }
    for (int i = 0; i <= n; ++i) {
      b[0][i] = low[i];
      b[1][i] = n * ((i > 0 ? one[i - 1] : 0.0) - (i < n ? one[i] : 0.0));
      b[2][i] = n < 2
                    ? 0.0
                    : n * (n - 1.0) *
                          ((i > 1 ? two[i - 2] : 0.0) - 2.0 * (i > 0 && i < n ? two[i - 1] : 0.0) +
                           (i < n - 1 ? two[i] : 0.0));
    }
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Basis()]] - `method` [EXTRACTED]
- [[b_4]] - `defines` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284