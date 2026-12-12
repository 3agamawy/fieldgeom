---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 455"
location: "L484"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_455
---

# by_cell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:484](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:484)

```cpp
std::map<view::Cell, const view::Witness*> by_cell(const view::WitnessCache& cache) {
  std::map<view::Cell, const view::Witness*> out;
  for (const view::Witness& w : cache.points) out[w.cell] = &w;
  return out;
}
```
<!-- context:end -->

## Connections
- [[Cell_15]] - `references` [EXTRACTED]
- [[TEST()_40]] - `calls` [EXTRACTED]
- [[Witness_6]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[map_13]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_455