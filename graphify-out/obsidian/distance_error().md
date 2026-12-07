---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# distance_error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:49)

```cpp
double distance_error(double H, double D, double radii) {
  return kU * (70.0 * H + 12.0 * (D + radii));
}
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-edge_entry()]] - `calls` [EXTRACTED]
- [[dot-face()_2]] - `calls` [EXTRACTED]
- [[dot-visit()]] - `calls` [EXTRACTED]
- [[dot-write()]] - `calls` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89