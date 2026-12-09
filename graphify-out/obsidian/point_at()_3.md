---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Community 322"
location: "L268"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_322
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
- [[dot-at_side()]] - `calls` [INFERRED]
- [[dot-join()_3]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-place()_2]] - `calls` [INFERRED]
- [[dot-settle()_2]] - `calls` [INFERRED]
- [[dot-walk()_2]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[PatchFacebuild()]] - `calls` [INFERRED]
- [[Stretch]] - `references` [EXTRACTED]
- [[TEST()_6]] - `calls` [INFERRED]
- [[box_of()_1]] - `calls` [EXTRACTED]
- [[brute()]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cross_pieces()]] - `calls` [INFERRED]
- [[end_of()]] - `calls` [EXTRACTED]
- [[from_frame()]] - `calls` [EXTRACTED]
- [[intersect()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[middle_of()]] - `calls` [INFERRED]
- [[nearest_on_line()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_322