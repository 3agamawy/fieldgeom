---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 296"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_296
---

# .derived()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::derived` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:182](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:182)

```cpp
  // Derivative number a in s and b in t.
  static Cubic derived(const Cubic& f, int a, int b) {
    Cubic out;
    for (int i = a; i < 4; ++i) {
      for (int j = b; j < 4; ++j) {
        double by = 1.0;
        for (int k = 0; k < a; ++k) {
          by *= i - k;
        }
        for (int k = 0; k < b; ++k) {
          by *= j - k;
        }
        out.c[i - a][j - b] = by * f.c[i][j];
      }
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_1]] - `calls` [EXTRACTED]
- [[Cubic_1]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_296