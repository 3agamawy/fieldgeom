---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:48)

```cpp
  bool fail(std::string message) {
    if (error_.message.empty()) {
      error_.line = line_;
      error_.column = static_cast<std::uint32_t>(at_ - line_start_) + 1;
      error_.message = std::move(message);
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-array()]] - `calls` [EXTRACTED]
- [[dot-document()]] - `calls` [EXTRACTED]
- [[dot-hex4()]] - `calls` [EXTRACTED]
- [[dot-number()_2]] - `calls` [EXTRACTED]
- [[dot-object()]] - `calls` [EXTRACTED]
- [[dot-string()]] - `calls` [EXTRACTED]
- [[dot-utf8()]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[dot-word()]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names