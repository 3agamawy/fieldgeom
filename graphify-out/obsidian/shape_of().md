---
source_file: "src/feature/check.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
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
- [[Shape_11]] - `references` [EXTRACTED]
- [[face_count()]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders