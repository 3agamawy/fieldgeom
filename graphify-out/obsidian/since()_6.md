---
source_file: "src/api/simulator.cpp"
type: "code"
community: "Community 309"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_309
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulator.cpp]] · [src/api/simulator.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:27)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[dot-simulate()_1]] - `calls` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[time_point_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_309