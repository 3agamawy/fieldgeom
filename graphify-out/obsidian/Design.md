---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# Design

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:44)

```cpp
struct Design {
  Graph g;
  NodeId root;
  std::map<std::uint64_t, std::uint64_t> was;  // the id a node had in the file, by its id here
};
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[field_apart_test.cpp]] - `contains` [EXTRACTED]
- [[g]] - `defines` [EXTRACTED]
- [[loaded()]] - `references` [EXTRACTED]
- [[map_1]] - `references` [EXTRACTED]
- [[read()]] - `references` [EXTRACTED]
- [[renumbered()]] - `references` [EXTRACTED]
- [[root_1]] - `defines` [EXTRACTED]
- [[uint64_t_1]] - `references` [EXTRACTED]
- [[was]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105