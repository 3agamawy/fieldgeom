---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# utf8_sequence()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:67)

```cpp
// Length of the well-formed UTF-8 sequence at p, or 0 when there is none.
std::size_t utf8_sequence(const char* p, const char* end) {
  const auto b0 = static_cast<unsigned char>(p[0]);
  std::size_t n = 0;
  unsigned char lo = 0x80;
  unsigned char hi = 0xBF;
  if (b0 >= 0xC2 && b0 <= 0xDF) {
    n = 2;
  } else if (b0 >= 0xE0 && b0 <= 0xEF) {
    n = 3;
    if (b0 == 0xE0) lo = 0xA0;  // no overlong forms
    if (b0 == 0xED) hi = 0x9F;  // no surrogates
  } else if (b0 >= 0xF0 && b0 <= 0xF4) {
    n = 4;
    if (b0 == 0xF0) lo = 0x90;
    if (b0 == 0xF4) hi = 0x8F;
  } else {
    return 0;
  }
  if (static_cast<std::size_t>(end - p) < n) return 0;
  const auto b1 = static_cast<unsigned char>(p[1]);
  if (b1 < lo || b1 > hi) return 0;
  for (std::size_t i = 2; i < n; ++i) {
    const auto b = static_cast<unsigned char>(p[i]);
    if (b < 0x80 || b > 0xBF) return 0;
  }
  return n;
}
```
<!-- context:end -->

## Connections
- [[dot-parse_string()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[size_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names