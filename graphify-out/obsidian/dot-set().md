---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 373"
location: "L423"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_373
---

# .set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:423](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:423)

```cpp
  static void set(float* out, Vec3 v) {
    out[0] = static_cast<float>(v.x);
    out[1] = static_cast<float>(v.y);
    out[2] = static_cast<float>(v.z);
  }
```
<!-- context:end -->

## Connections
- [[Finder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_373