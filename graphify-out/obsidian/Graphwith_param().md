---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L277"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Graph::with_param()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::with_param` · in [[graph.cpp]] · [src/graph/graph.cpp:277](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:277)

```cpp
Graph Graph::with_param(ParamId id, double value) const {
  Graph out = *this;
  for (Param& p : out.params_) {
    if (p.id == id) {
      p.value = value;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[ParamId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission