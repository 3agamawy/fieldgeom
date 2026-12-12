---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .spread()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::spread` · [bench/freeform_trial.cpp:112](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:112)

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
- [[dot-cut()_1]] - `calls` [EXTRACTED]
- [[Cubic]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_210