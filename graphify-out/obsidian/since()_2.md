---
source_file: "bench/census.cpp"
type: "code"
community: "Community 201"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[census.cpp]] · [bench/census.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/bench/census.cpp:27)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[census.cpp]] - `contains` [EXTRACTED]
- [[main()_5]] - `calls` [EXTRACTED]
- [[time_point_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201