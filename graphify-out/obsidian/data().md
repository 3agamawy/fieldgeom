---
source_file: "tests/cli_test.cpp"
type: "code"
community: "CLI Tests"
location: "L19"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/CLI_Tests
---

# data()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:19](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:19)

```cpp
std::string data(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/CLI_Tests