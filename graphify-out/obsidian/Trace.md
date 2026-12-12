---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L607"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# Trace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:607](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:607)

```cpp
  // Both are turned about the line through c along n: they meet in circles around it. In the
  // half-plane from that line each of them is a line or a circle.
  struct Trace {
    bool round;
    double r, z;    // a point of the line, or the centre
    double dr, dz;  // the line's direction
    double radius;
  };
```
<!-- context:end -->

## Connections
- [[Finder]] - `method` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[dr]] - `defines` [EXTRACTED]
- [[dz_1]] - `defines` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[r_3]] - `defines` [EXTRACTED]
- [[radius_7]] - `defines` [EXTRACTED]
- [[round_5]] - `defines` [EXTRACTED]
- [[z_14]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28