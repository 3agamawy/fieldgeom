---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L396"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .simplify()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::simplify` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:396](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:396)

```cpp
  void simplify(const std::vector<Sample>& piece, std::size_t first, std::size_t last) {
    double worst = -1.0;
    std::size_t at = first;
    double band = 0.0;
    bool fine = true;
    for (std::size_t i = first; i < last; ++i) {
      double on = 0.0;
      double flat = 0.0;
      if (i > first) {
        stray(piece[first], piece[last], piece[i], on, flat);
        fine = fine && straight(on, flat);
        if (on + 0.05 * flat > worst) {
          worst = on + 0.05 * flat;
          at = i;
        }
      }
      band = std::max(band, flat + piece[i].off);
    }
    if (!fine) {
      simplify(piece, first, at);
      simplify(piece, at, last);
      return;
    }
    PatchFace::Side side;
    for (const int k : {0, 1}) {
      side.a[k] = piece[first].at[k];
      side.b[k] = piece[last].at[k];
    }
    const double span = f_.scale_[0] * (hi_[0] - lo_[0]) + f_.scale_[1] * (hi_[1] - lo_[1]);
    side.band = 2.0 * band + 1e-9 + 1e-10 * span + s_.error;
    if (scaled(side.a, side.b) > 0.0) {
      f_.sides_.push_back(side);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_14]] - `calls` [EXTRACTED]
- [[dot-scaled()]] - `calls` [EXTRACTED]
- [[dot-simplify()]] - `calls` [EXTRACTED]
- [[dot-straight()]] - `calls` [EXTRACTED]
- [[dot-stray()]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[Sample_2]] - `references` [EXTRACTED]
- [[size_t_50]] - `references` [EXTRACTED]
- [[vector_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155