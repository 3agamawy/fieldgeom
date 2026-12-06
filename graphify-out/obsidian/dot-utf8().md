---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L239"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .utf8()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:239](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:239)

```cpp
  // One character of a string that is not ASCII: checks that it is well-formed UTF-8 (no
  // overlong form, no surrogate, nothing above U+10FFFF) and copies it.
  bool utf8(std::string& out) {
    const auto byte = [&](std::size_t i) { return static_cast<unsigned char>(text_[at_ + i]); };
    const unsigned char lead = byte(0);
    std::size_t length = 0;
    std::uint32_t code = 0;
    std::uint32_t least = 0;
    if (lead >= 0xC2 && lead <= 0xDF) {
      length = 2;
      code = lead & 0x1FU;
      least = 0x80;
    } else if (lead >= 0xE0 && lead <= 0xEF) {
      length = 3;
      code = lead & 0x0FU;
      least = 0x800;
    } else if (lead >= 0xF0 && lead <= 0xF4) {
      length = 4;
      code = lead & 0x07U;
      least = 0x10000;
    } else {
      return fail("the text is not valid UTF-8");
    }
    if (text_.size() - at_ < length) {
      return fail("the text is not valid UTF-8");
    }
    for (std::size_t i = 1; i < length; ++i) {
      if ((byte(i) & 0xC0U) != 0x80U) {
        return fail("the text is not valid UTF-8");
      }
      code = (code << 6) | (byte(i) & 0x3FU);
    }
    if (code < least || code > 0x10FFFF || (code >= 0xD800 && code <= 0xDFFF)) {
      return fail("the text is not valid UTF-8");
    }
    out.append(text_.substr(at_, length));
    at_ += length;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-string()]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names