---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L277"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:277](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:277)

```cpp
  bool string(std::string& out) {
    ++at_;  // the opening quote
    for (;;) {
      if (!more()) {
        return fail("the text ends inside a string");
      }
      const unsigned char c = static_cast<unsigned char>(peek());
      if (c == '"') {
        ++at_;
        return true;
      }
      if (c < 0x20) {
        return fail("a control character inside a string must be written as an escape");
      }
      if (c >= 0x80) {
        if (!utf8(out)) {
          return false;
        }
        continue;
      }
      if (c != '\\') {
        out += static_cast<char>(c);
        ++at_;
        continue;
      }
      ++at_;
      if (!more()) {
        return fail("the text ends inside a string");
      }
      const char escape = peek();
      ++at_;
      switch (escape) {
        case '"':
        case '\\':
        case '/':
          out += escape;
          break;
        case 'b':
          out += '\b';
          break;
        case 'f':
          out += '\f';
          break;
        case 'n':
          out += '\n';
          break;
        case 'r':
          out += '\r';
          break;
        case 't':
          out += '\t';
          break;
        case 'u': {
          std::uint32_t code = 0;
          if (!hex4(code)) {
            return false;
          }
          if (code >= 0xDC00 && code <= 0xDFFF) {
            return fail("a \\u escape holds the second half of a pair without the first");
          }
          if (code >= 0xD800 && code <= 0xDBFF) {
            std::uint32_t low = 0;
            if (text_.substr(at_, 2) != "\\u") {
              return fail("a \\u escape holds the first half of a pair without the second");
            }
            at_ += 2;
            if (!hex4(low)) {
              return false;
            }
            if (low < 0xDC00 || low > 0xDFFF) {
              return fail("a \\u escape holds the first half of a pair without the second");
            }
            code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
          }
          append_utf8(out, code);
          break;
        }
        default:
          --at_;
          return fail("this escape is not one JSON has");
```
*… 3 more lines: [src/core/json_value.cpp:277-359](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:277)*
<!-- context:end -->

## Connections
- [[dot-append_utf8()]] - `calls` [EXTRACTED]
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-hex4()]] - `calls` [EXTRACTED]
- [[dot-more()]] - `calls` [EXTRACTED]
- [[dot-object()]] - `calls` [EXTRACTED]
- [[dot-peek()_1]] - `calls` [EXTRACTED]
- [[dot-utf8()]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names