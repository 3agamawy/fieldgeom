---
source_file: "tests/cli_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# data()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:27)

```cpp
std::string data(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_5]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[load()]] - `calls` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types