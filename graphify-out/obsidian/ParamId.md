---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Fixture Shell Emission"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# ParamId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::ParamId` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:52)

```cpp
struct ParamId {
  std::uint64_t v = 0;
  friend constexpr auto operator<=>(const ParamId&, const ParamId&) = default;
};
```
<!-- context:end -->

## Connections
- [[Graphadd_param()]] - `references` [EXTRACTED]
- [[Graphfind_param()]] - `references` [EXTRACTED]
- [[Graphwith_param()]] - `references` [EXTRACTED]
- [[Param]] - `references` [EXTRACTED]
- [[SetParam]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[uint64_t_17]] - `references` [EXTRACTED]
- [[v_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission