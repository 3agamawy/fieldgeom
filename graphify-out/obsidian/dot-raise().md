---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 260"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
---

# .raise()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::raise` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:166)

```cpp
  // Control point i of degree n and control point a of degree 3 count this much in control point
  // i + a of their product.
  static void raise(int n, double (&to)[kMaxSurfaceDegree + 1][4]) {
    const auto choose = [](int m, int k) {
      double c = 1.0;
      for (int i = 0; i < k; ++i) {
        c = c * (m - i) / (i + 1);
      }
      return c;
    };
    for (int i = 0; i <= n; ++i) {
      for (int a = 0; a < 4; ++a) {
        to[i][a] = choose(n, i) * choose(3, a) / choose(n + 3, i + a);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-PatchExport()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260