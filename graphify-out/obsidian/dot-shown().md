---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L180"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .shown()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:180](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:180)

```cpp
  std::string shown(char c) const {
    if (at_end()) return "the end of the file";
    if (static_cast<unsigned char>(c) >= 0x80) return "a byte outside the basic character set";
    return std::string("'") + c + "'";
  }
```
<!-- context:end -->

## Connections
- [[dot-at_end()]] - `calls` [EXTRACTED]
- [[dot-parse_data_section()]] - `calls` [EXTRACTED]
- [[dot-parse_header()]] - `calls` [EXTRACTED]
- [[dot-parse_instance()]] - `calls` [EXTRACTED]
- [[dot-parse_list_body()]] - `calls` [EXTRACTED]
- [[dot-parse_param()]] - `calls` [EXTRACTED]
- [[dot-read_keyword()]] - `calls` [EXTRACTED]
- [[dot-run()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names