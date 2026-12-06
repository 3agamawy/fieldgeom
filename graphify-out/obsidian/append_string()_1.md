---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# append_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json.cpp]] · [src/core/json.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:42)

```cpp
void append_string(std::string& out, std::string_view value) {
  static const char kHex[] = "0123456789abcdef";
  out += '"';
  for (std::size_t i = 0; i < value.size();) {
    const unsigned char c = static_cast<unsigned char>(value[i]);
    if (c == '"' || c == '\\') {
      out += '\\';
      out += static_cast<char>(c);
      ++i;
    } else if (c == '\n') {
      out += "\\n";
      ++i;
    } else if (c == '\t') {
      out += "\\t";
      ++i;
    } else if (c < 0x20 || c == 0x7F || c == '<') {
      out += "\\u00";
      out += kHex[c >> 4];
      out += kHex[c & 15];
      ++i;
    } else if (c < 0x80) {
      out += static_cast<char>(c);
      ++i;
    } else if (const std::size_t n = utf8_length(value, i); n != 0) {
      out.append(value, i, n);
      i += n;
    } else {
      out += "\\ufffd";
      ++i;
    }
  }
  out += '"';
}
```
<!-- context:end -->

## Connections
- [[JsonWriterkey()]] - `calls` [EXTRACTED]
- [[JsonWritertext()]] - `calls` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]
- [[json_string()]] - `calls` [EXTRACTED]
- [[string_26]] - `references` [EXTRACTED]
- [[string_view_19]] - `references` [EXTRACTED]
- [[utf8_length()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping