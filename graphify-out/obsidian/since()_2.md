---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 250"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_250
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:30)

```cpp
double since(Clock::time_point t) {
  return std::chrono::duration<double>(Clock::now() - t).count();
}
```
<!-- context:end -->

## Connections
- [[dot-ask()]] - `calls` [EXTRACTED]
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[extract()]] - `calls` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[time_point_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_250