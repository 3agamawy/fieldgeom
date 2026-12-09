---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:40](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:40)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[run()_2]] - `calls` [EXTRACTED]
- [[simulate()]] - `calls` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[time_point_3]] - `references` [EXTRACTED]
- [[timed()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162