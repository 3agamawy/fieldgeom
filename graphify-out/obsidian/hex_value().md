---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# hex_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:27)

```cpp
constexpr int hex_value(char c) {
  if (is_digit(c)) return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return -1;
}
```
<!-- context:end -->

## Connections
- [[dot-parse_binary()]] - `calls` [EXTRACTED]
- [[dot-parse_string()]] - `calls` [EXTRACTED]
- [[is_digit()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names