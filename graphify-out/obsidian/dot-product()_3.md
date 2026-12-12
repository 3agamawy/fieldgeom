---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .product()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::product` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:205](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:205)

```cpp
  static Range product(const Cubic& f, const Cubic& g) {
    double sum[7][7] = {};
    for (int k = 0; k < 256; ++k) {
      sum[k / 64 + k / 4 % 4][k / 16 % 4 + k % 4] +=
          dot(f.c[k / 64][k / 16 % 4], g.c[k / 4 % 4][k % 4]);
    }
    Range out{sum[0][0], 0.0, {}};
    for (int k = 1; k < 49; ++k) {
      const double one = std::ldexp(std::fabs(sum[k / 7][k % 7]), -(k / 7) - k % 7);
      out.off += one;
      out.with[0] += k / 7 > 0 ? one : 0.0;
      out.with[1] += k % 7 > 0 ? one : 0.0;
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_2]] - `calls` [EXTRACTED]
- [[Cubic_1]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[Range_4]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_26