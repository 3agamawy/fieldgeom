---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .size_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:146)

```cpp
  static double size_of(const Shape& s) {
    return std::fabs(s.k[0]) + std::fabs(s.k[1]) + std::fabs(s.k[2]) + std::fabs(s.k[3]);
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-find_one()]] - `calls` [EXTRACTED]
- [[dot-rounded()]] - `calls` [EXTRACTED]
- [[dot-same()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293