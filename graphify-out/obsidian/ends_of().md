---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# ends_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:96](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:96)

```cpp
Ends ends_of(const Stretch& st, const IVec3& p) {
  Ends e;
  e.p0 = start_of(st);
  e.p1 = end_of(st);
  e.e0 = norm(p - e.p0);
  e.e1 = norm(p - e.p1);
  return e;
}
```
<!-- context:end -->

## Connections
- [[Ends]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[end_of()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `calls` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity