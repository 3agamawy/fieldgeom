---
source_file: "tests/cli_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# shape()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:30)

```cpp
std::string shape(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_7]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types