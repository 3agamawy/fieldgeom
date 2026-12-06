---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L10"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# utf8_length()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json.cpp]] · [src/core/json.cpp:10](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:10)

```cpp
// The length of the valid UTF-8 sequence that starts at s[i], or 0.
std::size_t utf8_length(std::string_view s, std::size_t i) {
  const auto byte = [&](std::size_t k) { return static_cast<unsigned char>(s[k]); };
  const unsigned char c = byte(i);
  std::size_t n = 0;
  std::uint32_t least = 0;
  std::uint32_t code = 0;
  if (c < 0x80) {
    return 1;
  } else if ((c & 0xE0) == 0xC0) {
    n = 2;
    least = 0x80;
    code = c & 0x1Fu;
  } else if ((c & 0xF0) == 0xE0) {
    n = 3;
    least = 0x800;
    code = c & 0x0Fu;
  } else if ((c & 0xF8) == 0xF0) {
    n = 4;
    least = 0x10000;
    code = c & 0x07u;
  } else {
    return 0;
  }
  if (i + n > s.size()) return 0;
  for (std::size_t k = 1; k < n; ++k) {
    if ((byte(i + k) & 0xC0) != 0x80) return 0;
    code = (code << 6) | (byte(i + k) & 0x3Fu);
  }
  const bool surrogate = code >= 0xD800 && code <= 0xDFFF;
  return code >= least && code <= 0x10FFFF && !surrogate ? n : 0;
}
```
<!-- context:end -->

## Connections
- [[append_string()_1]] - `calls` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]
- [[size_t_5]] - `references` [EXTRACTED]
- [[string_view_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping