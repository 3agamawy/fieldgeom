---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# hex_to()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:27)

```cpp
bool hex_to(std::string_view text, ResourceId& id) {
  if (text.size() != 2 * id.hash.size()) {
    return false;
  }
  for (std::size_t i = 0; i < text.size(); ++i) {
    const char c = text[i];
    int digit = 0;
    if (c >= '0' && c <= '9') {
      digit = c - '0';
    } else if (c >= 'a' && c <= 'f') {
      digit = c - 'a' + 10;
    } else {
      return false;
    }
    std::uint8_t& byte = id.hash[i / 2];
    byte = static_cast<std::uint8_t>(i % 2 == 0 ? digit << 4 : byte | digit);
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-node()]] - `calls` [EXTRACTED]
- [[ResourceId]] - `references` [EXTRACTED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[string_view_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names