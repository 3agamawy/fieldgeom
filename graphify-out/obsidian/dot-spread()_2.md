---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .spread()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::spread` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:196](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:196)

```cpp
  // How far a place is from the one in the middle at most.
  static double spread(const Cubic& f) {
    double sum = 0.0;
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        sum += i + j > 0 ? std::ldexp(norm(f.c[i][j]), -i - j) : 0.0;
      }
    }
    return sum;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_2]] - `calls` [EXTRACTED]
- [[Cubic_1]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_26