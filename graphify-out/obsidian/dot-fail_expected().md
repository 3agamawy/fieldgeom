---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .fail_expected()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:159](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:159)

```cpp
  bool fail_expected(std::string message) {  // something is missing after the last token
    if (!failed_) {
      failed_ = true;
      error_ = std::move(message);
      error_line_ = at_end() ? line_ : prev_line_;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-at_end()]] - `calls` [EXTRACTED]
- [[dot-parse_enum()]] - `calls` [EXTRACTED]
- [[dot-parse_header()]] - `calls` [EXTRACTED]
- [[dot-parse_instance()]] - `calls` [EXTRACTED]
- [[dot-parse_param()]] - `calls` [EXTRACTED]
- [[dot-parse_record()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names