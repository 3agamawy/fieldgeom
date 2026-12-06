---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Expected Part Data"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
---

# .swapped()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:178](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:178)

```cpp
  static DistanceClass swapped(const DistanceClass& c) {
    return {c.inside, c.outside, c.lipschitz, c.complete};
  }
```
<!-- context:end -->

## Connections
- [[dot-rule()]] - `calls` [EXTRACTED]
- [[Classifier]] - `method` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data