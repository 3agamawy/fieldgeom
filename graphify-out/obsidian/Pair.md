---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Parameter Value Kinds"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parameter_Value_Kinds
---

# Pair

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:67)

```cpp
struct Pair {
  std::shared_ptr<const Program> solid;
  std::shared_ptr<const Program> twin;
  NodeId leaf;
};
```
<!-- context:end -->

## Connections
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[both()_1]] - `references` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[leaf_3]] - `defines` [EXTRACTED]
- [[shared_ptr_11]] - `references` [EXTRACTED]
- [[solid_7]] - `defines` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[twin_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parameter_Value_Kinds