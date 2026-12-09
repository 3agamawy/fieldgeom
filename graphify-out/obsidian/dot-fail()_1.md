---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 18"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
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
- [[dot-known()_1]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-node()]] - `calls` [EXTRACTED]
- [[dot-param()]] - `calls` [EXTRACTED]
- [[dot-read()_2]] - `calls` [EXTRACTED]
- [[dot-scalars()]] - `calls` [EXTRACTED]
- [[dot-small()]] - `calls` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]
- [[string_view_10]] - `references` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18