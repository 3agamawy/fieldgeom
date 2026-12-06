---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Fixture Shell Emission"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Param

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Param` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:100)

```cpp
struct Param {
  ParamId id;
  std::string name;
  double value = 0.0;
  friend bool operator==(const Param&, const Param&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-param()]] - `references` [EXTRACTED]
- [[dot-params()]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Graphfind_param()]] - `references` [EXTRACTED]
- [[Graphrestore()]] - `references` [EXTRACTED]
- [[ParamId]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[id_12]] - `defines` [EXTRACTED]
- [[name_19]] - `defines` [EXTRACTED]
- [[string_6]] - `references` [EXTRACTED]
- [[value_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission