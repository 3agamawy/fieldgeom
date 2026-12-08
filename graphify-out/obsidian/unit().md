---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:64](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:64)

```cpp
Vec3 unit(const Vec3& v) {
  const double len = norm(v);
  return len > 0.0 ? v / len : Vec3{};
}
```
<!-- context:end -->

## Connections
- [[dot-edge()_3]] - `calls` [EXTRACTED]
- [[dot-edge_entries()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[dot-faces()]] - `calls` [INFERRED]
- [[dot-leaving()]] - `calls` [INFERRED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[dot-normal_of()]] - `calls` [EXTRACTED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[dot-take_apart()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[chain_of()]] - `calls` [EXTRACTED]
- [[corners_of()]] - `calls` [EXTRACTED]
- [[grows_at()]] - `calls` [EXTRACTED]
- [[left_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157