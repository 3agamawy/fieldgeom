---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .derived()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::derived` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:99)

```cpp
  // Derivative number a in s and b in t.
  static Cubic derived(const Cubic& f, int a, int b) {
    Cubic out;
    for (int i = a; i < 4; ++i) {
      for (int j = b; j < 4; ++j) {
        double by = 1.0;
        for (int k = 0; k < a; ++k) by *= i - k;
        for (int k = 0; k < b; ++k) by *= j - k;
        out.c[i - a][j - b] = by * f.c[i][j];
      }
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()]] - `calls` [EXTRACTED]
- [[Cubic]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210