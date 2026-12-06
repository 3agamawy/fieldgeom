---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# is_primitive()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:26)

```cpp
bool is_primitive(compile::LeafKind k) { return static_cast<int>(k) < prim::kShapeCount; }
```
<!-- context:end -->

## Connections
- [[LeafKind]] - `references` [EXTRACTED]
- [[face_count()_1]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[sample_leaf()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds