---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# from_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:23)

```cpp
IVec3 from_frame(const Frame3& f, const IVec3& l) { return IVec3(f.origin) + turned(f, l); }
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[foot()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `calls` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[turned()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity