---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:149](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:149)

```cpp
  static double along(const Shape& a, int i, const Shape& b, int j) {
    return a.turn[i][0] * b.turn[j][0] + a.turn[i][1] * b.turn[j][1] + a.turn[i][2] * b.turn[j][2];
  }
```
<!-- context:end -->

## Connections
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[dot-find_one()]] - `calls` [EXTRACTED]
- [[dot-same_turn()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293