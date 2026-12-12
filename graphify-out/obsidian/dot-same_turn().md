---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L251"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .same_turn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:251](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:251)

```cpp
  static bool same_turn(const Shape& a, const Shape& b) {
    for (int r = 0; r < 3; ++r) {
      if (along(a, r, b, r) < 1.0 - 1e-15) return false;
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-along()_2]] - `calls` [EXTRACTED]
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293