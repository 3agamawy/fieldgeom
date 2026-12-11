---
source_file: "bench/draw_check.cpp"
type: "code"
community: "Community 301"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[draw_check.cpp]] · [bench/draw_check.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/bench/draw_check.cpp:26)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[draw_check.cpp]] - `contains` [EXTRACTED]
- [[main()_10]] - `calls` [EXTRACTED]
- [[time_point_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301