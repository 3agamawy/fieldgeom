---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L214"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .hex4()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:214](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:214)

```cpp
  bool hex4(std::uint32_t& out) {
    if (text_.size() - at_ < 4) {
      return fail("the text ends inside a \\u escape");
    }
    out = 0;
    for (int i = 0; i < 4; ++i) {
      const char c = text_[at_ + static_cast<std::size_t>(i)];
      std::uint32_t digit = 0;
      if (c >= '0' && c <= '9') {
        digit = static_cast<std::uint32_t>(c - '0');
      } else if (c >= 'a' && c <= 'f') {
        digit = static_cast<std::uint32_t>(c - 'a') + 10;
      } else if (c >= 'A' && c <= 'F') {
        digit = static_cast<std::uint32_t>(c - 'A') + 10;
      } else {
        return fail("a \\u escape needs four hexadecimal digits");
      }
      out = out * 16 + digit;
    }
    at_ += 4;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-string()]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names