---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# shape_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:27)

```cpp
prim::Shape shape_of(compile::LeafKind k) { return static_cast<prim::Shape>(k); }
```
<!-- context:end -->

## Connections
- [[LeafKind]] - `references` [EXTRACTED]
- [[Shape_12]] - `references` [EXTRACTED]
- [[face_count()_1]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds