---
source_file: "bench/engine_race.cpp"
type: "code"
community: "Community 228"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_228
---

# middle_of_three()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine_race.cpp]] · [bench/engine_race.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp:45)

```cpp
template <class Work>
double middle_of_three(const Work& work) {
  std::array<double, 3> t{once(work), once(work), once(work)};
  std::sort(t.begin(), t.end());
  return t[1];
}
```
<!-- context:end -->

## Connections
- [[engine_race.cpp]] - `contains` [EXTRACTED]
- [[main()_8]] - `calls` [EXTRACTED]
- [[once()]] - `calls` [EXTRACTED]
- [[processor()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_228