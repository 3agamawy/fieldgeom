---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L289"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# end_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:289](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:289)

```cpp
IVec3 end_of(const Stretch& st) {
  return st.kind == CurveKind::Line ? point_at(st, Interval(st.t1))
                                    : point_at(st, Interval(st.d1.c), Interval(st.d1.s));
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[box_of()_1]] - `calls` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[ends_of()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity