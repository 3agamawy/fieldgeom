---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L794"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .load_shape()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:794](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:794)

```cpp
  std::string load_shape(const std::string& name) {
    return load_text(name, slurp(shape_path(name)));
  }
```
<!-- context:end -->

## Connections
- [[dot-load_text()]] - `calls` [EXTRACTED]
- [[dot-shape_path()]] - `calls` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[slurp()]] - `calls` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43