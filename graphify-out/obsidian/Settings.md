---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 326"
location: "L343"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_326
---

# Settings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:343](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:343)

```cpp
struct Settings {
  std::size_t runs = 0;  // more than none: only simulations
  std::size_t raster = 32;
  std::size_t points = 16'000'000;
  std::size_t check = 1'000'000;
  std::size_t reference = 200'000;  // points that time the reference
  unsigned threads = std::max(1U, std::thread::hardware_concurrency());
  bool near = false;  // also points near the faces
  bool only_build = false;
  bool show_gaps = false;  // also print the points that are right only within the file's gaps
  fg::brep::BrickOptions bricks;
};
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `references` [EXTRACTED]
- [[bricks_2]] - `defines` [EXTRACTED]
- [[check_3]] - `defines` [EXTRACTED]
- [[near_7]] - `defines` [EXTRACTED]
- [[only_build]] - `defines` [EXTRACTED]
- [[points_12]] - `defines` [EXTRACTED]
- [[raster]] - `defines` [EXTRACTED]
- [[reference_2]] - `defines` [EXTRACTED]
- [[run()_1]] - `references` [EXTRACTED]
- [[runs_3]] - `defines` [EXTRACTED]
- [[show_gaps]] - `defines` [EXTRACTED]
- [[size_t_13]] - `references` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[threads_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_326