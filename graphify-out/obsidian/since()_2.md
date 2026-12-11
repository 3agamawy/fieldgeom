---
source_file: "bench/face_work.cpp"
type: "code"
community: "Community 211"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_work.cpp]] · [bench/face_work.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp:30)

```cpp
double since(Clock::time_point from) {
  return std::chrono::duration<double>(Clock::now() - from).count();
}
```
<!-- context:end -->

## Connections
- [[dot-eval()_7]] - `calls` [EXTRACTED]
- [[face_work.cpp]] - `contains` [EXTRACTED]
- [[main()_3]] - `calls` [EXTRACTED]
- [[time_point_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211