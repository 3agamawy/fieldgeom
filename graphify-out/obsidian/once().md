---
source_file: "bench/engine_race.cpp"
type: "code"
community: "Community 228"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_228
---

# once()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine_race.cpp]] · [bench/engine_race.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp:38)

```cpp
template <class Work>
double once(const Work& work) {
  const Clock::time_point start = Clock::now();
  work();
  return std::chrono::duration<double>(Clock::now() - start).count();
}
```
<!-- context:end -->

## Connections
- [[engine_race.cpp]] - `contains` [EXTRACTED]
- [[main()_5]] - `calls` [EXTRACTED]
- [[middle_of_three()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_228