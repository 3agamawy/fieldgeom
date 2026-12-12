---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .across()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::across` · [bench/freeform_trial.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:122)

```cpp
  // The most that the product of a place of f, from the middle, and any of g can be.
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
- [[Cubic]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[dot()_4]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_210