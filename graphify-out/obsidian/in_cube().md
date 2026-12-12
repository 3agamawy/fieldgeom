---
source_file: "tests/stock_test.cpp"
type: "code"
community: "Community 170"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# in_cube()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock_test.cpp]] · [tests/stock_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:54)

```cpp
// How deep p is in the cube, above 0 inside it.
double in_cube(const Vec3& p) {
  return std::min({p.x, p.y, p.z, 40.0 - p.x, 40.0 - p.y, 40.0 - p.z});
}
```
<!-- context:end -->

## Connections
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[stock_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170