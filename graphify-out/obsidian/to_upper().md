---
source_file: "src/step/part21.cpp"
type: "code"
community: "Exchange-File Parser"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Parser
---

# to_upper()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:26)

```cpp
constexpr char to_upper(char c) { return is_lower(c) ? static_cast<char>(c - 'a' + 'A') : c; }
```
<!-- context:end -->

## Connections
- [[dot-looking_at()]] - `calls` [EXTRACTED]
- [[dot-parse_binary()]] - `calls` [EXTRACTED]
- [[dot-parse_enum()]] - `calls` [EXTRACTED]
- [[dot-read_keyword()]] - `calls` [EXTRACTED]
- [[dot-read_word()]] - `calls` [EXTRACTED]
- [[is_lower()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Parser