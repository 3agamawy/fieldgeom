---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 187"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# data()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:28)

```cpp
std::string data(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_4]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[load()_1]] - `calls` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]
- [[without_a_box()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187