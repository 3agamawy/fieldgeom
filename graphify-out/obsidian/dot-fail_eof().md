---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .fail_eof()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:167](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:167)

```cpp
  bool fail_eof(std::string_view inside) {
    if (!failed_) {
      failed_ = true;
      eof_ = true;
      error_ = "the file ends inside " + std::string(inside);
      error_line_ = line_;
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-parse_binary()]] - `calls` [EXTRACTED]
- [[dot-parse_header()]] - `calls` [EXTRACTED]
- [[dot-parse_instance()]] - `calls` [EXTRACTED]
- [[dot-parse_list_body()]] - `calls` [EXTRACTED]
- [[dot-parse_param()]] - `calls` [EXTRACTED]
- [[dot-parse_record()]] - `calls` [EXTRACTED]
- [[dot-parse_string()]] - `calls` [EXTRACTED]
- [[dot-skip_comment()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[string_view_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names