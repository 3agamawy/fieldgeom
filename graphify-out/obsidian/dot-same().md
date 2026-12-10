---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 146"
location: "L298"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .same()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:298](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:298)

```cpp
  static bool same(double a, double b, const Shape& in) {
    return std::fabs(a - b) <= kSame * size_of(in);
  }
```
<!-- context:end -->

## Connections
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[dot-size_of()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146