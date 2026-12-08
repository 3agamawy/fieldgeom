---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L311"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# hull_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:311](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:311)

```cpp
IVec3 hull_of(const IVec3* c, int n) {
  IVec3 out = c[0];
  for (int i = 1; i <= n; ++i) {
    out = hull(out, c[i]);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[point_at()_2]] - `calls` [EXTRACTED]
- [[short_arc()]] - `calls` [EXTRACTED]
- [[way_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6