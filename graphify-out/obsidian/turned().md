---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# turned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:20)

```cpp
// A direction given in the frame, in the world.
IVec3 turned(const Frame3& f, const IVec3& l) {
  return l.x * IVec3(f.x) + l.y * IVec3(f.y) + l.z * IVec3(f.z);
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[foot()]] - `calls` [EXTRACTED]
- [[from_frame()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[normal_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity