---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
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
- [[compare()_1]] - `references` [EXTRACTED]
- [[leaf_17]] - `defines` [EXTRACTED]
- [[shared_ptr_30]] - `references` [EXTRACTED]
- [[solid_11]] - `defines` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[twin_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts