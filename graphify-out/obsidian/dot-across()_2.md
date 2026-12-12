---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L221"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .across()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::across` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:221](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:221)

```cpp
  // The most that a place of f, from the middle, times any of g can be.
  static double across(const Cubic& f, const Cubic& g) {
    double sum = 0.0;
    for (int k = 16; k < 256; ++k) {
      sum += std::ldexp(std::fabs(dot(f.c[k / 64][k / 16 % 4], g.c[k / 4 % 4][k % 4])),
                        -(k / 64) - k / 16 % 4 - k / 4 % 4 - k % 4);
    }
    return sum;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_1]] - `calls` [EXTRACTED]
- [[Cubic_1]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_26