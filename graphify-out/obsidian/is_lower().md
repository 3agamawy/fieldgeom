---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# is_lower()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:23)

```cpp
constexpr bool is_lower(char c) { return c >= 'a' && c <= 'z'; }
```
<!-- context:end -->

## Connections
- [[dot-parse_enum()]] - `calls` [EXTRACTED]
- [[dot-read_keyword()]] - `calls` [EXTRACTED]
- [[is_letter()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[to_upper()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names