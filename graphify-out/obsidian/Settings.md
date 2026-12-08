---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L322"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# Settings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:322](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:322)

```cpp
struct Settings {
  std::size_t runs = 0;  // more than none: only simulations
  std::size_t raster = 32;
  std::size_t points = 16'000'000;
  std::size_t check = 1'000'000;
  bool only_build = false;
  bool show_gaps = false;  // also print the points that are right only within the file's gaps
  fg::brep::BrickOptions bricks;
};
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `references` [EXTRACTED]
- [[bricks_1]] - `defines` [EXTRACTED]
- [[check_1]] - `defines` [EXTRACTED]
- [[only_build]] - `defines` [EXTRACTED]
- [[points_8]] - `defines` [EXTRACTED]
- [[raster]] - `defines` [EXTRACTED]
- [[run()_2]] - `references` [EXTRACTED]
- [[runs_1]] - `defines` [EXTRACTED]
- [[show_gaps]] - `defines` [EXTRACTED]
- [[size_t_13]] - `references` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162