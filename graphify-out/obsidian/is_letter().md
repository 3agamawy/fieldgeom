---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# is_letter()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:25)

```cpp
constexpr bool is_letter(char c) { return is_upper(c) || is_lower(c) || c == '_'; }
```
<!-- context:end -->

## Connections
- [[dot-parse_data_section()]] - `calls` [EXTRACTED]
- [[dot-parse_enum()]] - `calls` [EXTRACTED]
- [[dot-parse_header()]] - `calls` [EXTRACTED]
- [[dot-parse_instance()]] - `calls` [EXTRACTED]
- [[dot-parse_param()]] - `calls` [EXTRACTED]
- [[dot-read_keyword()]] - `calls` [EXTRACTED]
- [[dot-read_word()]] - `calls` [EXTRACTED]
- [[dot-resync()]] - `calls` [EXTRACTED]
- [[dot-skip_section()]] - `calls` [EXTRACTED]
- [[is_lower()]] - `calls` [EXTRACTED]
- [[is_upper()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names