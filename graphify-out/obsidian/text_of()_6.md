---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# text_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:125](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:125)

```cpp
std::string text_of(double v) {
  char out[32];
  std::snprintf(out, sizeof out, "%.4f", v);
  return out;
}
```
<!-- context:end -->

## Connections
- [[simulate()_1]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]
- [[string_137]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97