---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L491"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# cell_options()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:491](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:491)

```cpp
CellOptions cell_options(const WitnessOptions& options) {
  CellOptions c;
  c.size = options.spacing;
  c.within_mm = options.within_mm;
  c.most = options.most;
  c.levels = options.levels;
  return c;
}
```
<!-- context:end -->

## Connections
- [[CellOptions]] - `references` [EXTRACTED]
- [[WitnessOptions]] - `references` [EXTRACTED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]
- [[witnesses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246