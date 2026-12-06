---
source_file: "src/step/part21.cpp"
type: "code"
community: "Community 46"
location: "L151"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# .fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:151](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:151)

```cpp
  // --- diagnostics -------------------------------------------------------------------------
  bool fail(std::string message) {  // something unexpected stands at the cursor
    if (!failed_) {
      failed_ = true;
      error_ = std::move(message);
      error_line_ = line_;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-parse_binary()]] - `calls` [EXTRACTED]
- [[dot-parse_data_section()]] - `calls` [EXTRACTED]
- [[dot-parse_enum()]] - `calls` [EXTRACTED]
- [[dot-parse_header()]] - `calls` [EXTRACTED]
- [[dot-parse_instance()]] - `calls` [EXTRACTED]
- [[dot-parse_list_body()]] - `calls` [EXTRACTED]
- [[dot-parse_number()]] - `calls` [EXTRACTED]
- [[dot-parse_param()]] - `calls` [EXTRACTED]
- [[dot-read_keyword()]] - `calls` [EXTRACTED]
- [[dot-read_uint()]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[TEST()_6]] - `calls` [INFERRED]
- [[TEST()_15]] - `calls` [INFERRED]
- [[string_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46