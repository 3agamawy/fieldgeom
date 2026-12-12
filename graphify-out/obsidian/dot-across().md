---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L428"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .across()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:428](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:428)

```cpp
  static Vec3 across(Vec3 n) {
    const Vec3 a = std::fabs(n.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
    const Vec3 x = cross(n, a);
    return (1.0 / norm(x)) * x;
  }
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [EXTRACTED]
- [[Finder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28