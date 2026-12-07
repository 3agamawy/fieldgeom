---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Community 141"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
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
- [[both()]] - `references` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[leaf_2]] - `defines` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[solid_3]] - `defines` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[twin_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141