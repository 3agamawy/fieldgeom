---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# data()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:36)

```cpp
std::string data(const std::string& name) {
  return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
}
```
<!-- context:end -->

## Connections
- [[TEST()_31]] - `calls` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[string_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity