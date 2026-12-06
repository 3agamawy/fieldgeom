---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# is_ignored()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:34)

```cpp
// Bytes the format ignores wherever they stand: line breaks and the other control characters.
constexpr bool is_ignored(unsigned char c) { return c < 0x20 || c == 0x7F; }
```
<!-- context:end -->

## Connections
- [[dot-looking_at()]] - `calls` [EXTRACTED]
- [[dot-looks_like_instance_start()]] - `calls` [EXTRACTED]
- [[dot-peek()]] - `calls` [EXTRACTED]
- [[dot-settle()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names