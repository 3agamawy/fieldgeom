---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# shape()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:30)

```cpp
std::string shape(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_39]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46