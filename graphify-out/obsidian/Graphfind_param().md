---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L312"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Graph::find_param()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::find_param` · in [[graph.cpp]] · [src/graph/graph.cpp:312](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:312)

```cpp
const Param* Graph::find_param(ParamId id) const {
  const auto it = std::lower_bound(params_.begin(), params_.end(), id,
                                   [](const Param& p, ParamId want) { return p.id < want; });
  return (it != params_.end() && it->id == id) ? &*it : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[Param]] - `references` [EXTRACTED]
- [[ParamId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission