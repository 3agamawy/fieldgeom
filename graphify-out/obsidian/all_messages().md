---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# all_messages()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:66](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:66)

```cpp
std::string all_messages(const fg::Diagnostics& d) {
  std::string out;
  for (const auto& item : d.items()) {
    out += item.code + " line " + std::to_string(item.line) + ": " + item.message + " [" +
           item.effect + "]\n";
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_55]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops