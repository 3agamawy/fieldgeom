---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 101"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_101
---

# Param

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Param` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:102](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:102)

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
- [[dot-params()]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[ParamId]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[id_1]] - `defines` [EXTRACTED]
- [[name_4]] - `defines` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[value_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_101