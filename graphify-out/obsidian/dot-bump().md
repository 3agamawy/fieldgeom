---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .bump()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:127)

```cpp
  void bump() {
    prev_line_ = line_;
    line_start_ = false;
    ++p_;
    settle();
  }
```
<!-- context:end -->

## Connections
- [[dot-expect_semicolon()]] - `calls` [EXTRACTED]
- [[dot-parse_binary()]] - `calls` [EXTRACTED]
- [[dot-parse_data_section()]] - `calls` [EXTRACTED]
- [[dot-parse_enum()]] - `calls` [EXTRACTED]
- [[dot-parse_header()]] - `calls` [EXTRACTED]
- [[dot-parse_instance()]] - `calls` [EXTRACTED]
- [[dot-parse_list_body()]] - `calls` [EXTRACTED]
- [[dot-parse_number()]] - `calls` [EXTRACTED]
- [[dot-parse_param()]] - `calls` [EXTRACTED]
- [[dot-parse_record()]] - `calls` [EXTRACTED]
- [[dot-parse_string()]] - `calls` [EXTRACTED]
- [[dot-read_keyword()]] - `calls` [EXTRACTED]
- [[dot-read_uint()]] - `calls` [EXTRACTED]
- [[dot-read_word()]] - `calls` [EXTRACTED]
- [[dot-resync()]] - `calls` [EXTRACTED]
- [[dot-run()]] - `calls` [EXTRACTED]
- [[dot-settle()]] - `calls` [EXTRACTED]
- [[dot-skip_comment()]] - `calls` [EXTRACTED]
- [[dot-skip_section()]] - `calls` [EXTRACTED]
- [[dot-skip_signature()]] - `calls` [EXTRACTED]
- [[dot-skip_space()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names