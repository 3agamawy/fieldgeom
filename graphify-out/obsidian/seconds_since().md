---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L458"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# seconds_since()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:458](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:458)

```cpp
double seconds_since(std::chrono::steady_clock::time_point start) {
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}
```
<!-- context:end -->

## Connections
- [[dot-run()_10]] - `calls` [EXTRACTED]
- [[dot-run()_15]] - `calls` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[time_point_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54