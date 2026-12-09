---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 212"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# shape()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:32)

```cpp
std::string shape(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212