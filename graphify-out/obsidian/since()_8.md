---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:43)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[check()_4]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[steady()_1]] - `calls` [EXTRACTED]
- [[time_point_10]] - `references` [EXTRACTED]
- [[versions()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69