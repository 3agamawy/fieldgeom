---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L806"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .change()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:806](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:806)

```cpp
  std::uint64_t change(const std::string& model) {
    return listed("models", model).get("change")->count;
  }
```
<!-- context:end -->

## Connections
- [[dot-listed()]] - `calls` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]
- [[uint64_t_59]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43