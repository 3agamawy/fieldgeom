---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .turned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:136)

```cpp
  // The box's frame with axis `up` as z. axis[i]: which axis of the box is axis i of the plate.
  static Shape turned(const Shape& b, int up, int* axis) {
    Shape s = b;
    for (int i = 0; i < 3; ++i) {
      axis[i] = (up + 1 + i) % 3;
      std::copy_n(b.turn[axis[i]], 3, s.turn[i]);
      s.k[i] = b.k[axis[i]];
    }
    s.kind = f::kPlate;
    return s;
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[dot-slot()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[Shape_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293