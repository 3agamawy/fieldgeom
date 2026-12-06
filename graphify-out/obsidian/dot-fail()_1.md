---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:231](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:231)

```cpp
  void fail(std::string_view code, std::uint32_t line, std::string message) {
    found_.add(Severity::Error, code, SourceRef{}, line, std::move(message),
               "The shape is not loaded.");
    ok_ = false;
  }
```
<!-- context:end -->

## Connections
- [[dot-datum()]] - `calls` [EXTRACTED]
- [[dot-feature()]] - `calls` [EXTRACTED]
- [[dot-id()]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-node()]] - `calls` [EXTRACTED]
- [[dot-param()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[dot-scalars()]] - `calls` [EXTRACTED]
- [[dot-small()]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[string_view_1]] - `references` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names