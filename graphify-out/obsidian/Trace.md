---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 355"
location: "L607"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_355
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
- [[dr]] - `defines` [EXTRACTED]
- [[dz_1]] - `defines` [EXTRACTED]
- [[r_5]] - `defines` [EXTRACTED]
- [[radius_6]] - `defines` [EXTRACTED]
- [[round_3]] - `defines` [EXTRACTED]
- [[z_17]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_355