---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L783"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .shape_path()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:783](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:783)

```cpp
  static std::string shape_path(const std::string& name) {
    return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
  }
```
<!-- context:end -->

## Connections
- [[dot-load_shape()]] - `calls` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43