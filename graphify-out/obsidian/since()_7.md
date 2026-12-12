---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 313"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_313
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:52)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[dot-compare()]] - `calls` [EXTRACTED]
- [[Direct]] - `calls` [EXTRACTED]
- [[Mesh]] - `calls` [EXTRACTED]
- [[Points_1]] - `calls` [EXTRACTED]
- [[plate()_1]] - `calls` [EXTRACTED]
- [[spring()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]
- [[time_point_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_313