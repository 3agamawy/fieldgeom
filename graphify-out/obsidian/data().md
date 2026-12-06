---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# data()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:26)

```cpp
std::string data(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[load()]] - `calls` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan