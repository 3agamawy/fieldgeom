---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L786"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .step_path()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:786](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:786)

```cpp
  static std::string step_path(const std::string& name) {
    return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
  }
```
<!-- context:end -->

## Connections
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43