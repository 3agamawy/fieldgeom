---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 219"
location: "L12"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# KindInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:12](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:12)

```cpp
struct KindInfo {
  std::string_view name;
  int min_inputs;
  int max_inputs;  // -1: any number
  int args;        // -1: Transform, which takes 3 or 12
  bool supported;
};
```
<!-- context:end -->

## Connections
- [[args_1]] - `defines` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[info()]] - `references` [EXTRACTED]
- [[max_inputs]] - `defines` [EXTRACTED]
- [[min_inputs]] - `defines` [EXTRACTED]
- [[name_22]] - `defines` [EXTRACTED]
- [[string_view_15]] - `references` [EXTRACTED]
- [[supported]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219