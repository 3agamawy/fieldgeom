---
source_file: "src/core/json_value.cpp"
type: "code"
community: "Community 230"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# .Parser()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:23)

```cpp
  Parser(std::string_view text, const JsonLimits& limits, JsonError& error)
      : text_(text), limits_(limits), error_(error) {}
```
<!-- context:end -->

## Connections
- [[JsonError]] - `references` [EXTRACTED]
- [[JsonLimits]] - `references` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[string_view_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230