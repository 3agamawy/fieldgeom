---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L268"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# point_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:268](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:268)

```cpp
IVec3 point_at(const Stretch& st, const Interval& t) {
  return IVec3(st.frame.origin) + t * IVec3(st.frame.x);
}
```
<!-- context:end -->

## Connections
- [[dot-lo()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[box_of()_1]] - `calls` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[end_of()]] - `calls` [EXTRACTED]
- [[from_frame()]] - `calls` [EXTRACTED]
- [[intersect()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_line()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity