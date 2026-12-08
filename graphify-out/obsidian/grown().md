---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# grown()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:38)

```cpp
Box3 grown(const Box3& b, double by) { return {b.lo - Vec3{by, by, by}, b.hi + Vec3{by, by, by}}; }
```
<!-- context:end -->

## Connections
- [[dot-curves()]] - `calls` [EXTRACTED]
- [[dot-hold_against_the_formula()]] - `calls` [EXTRACTED]
- [[dot-matters()]] - `calls` [EXTRACTED]
- [[dot-stretches()]] - `calls` [EXTRACTED]
- [[dot-take_apart()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20