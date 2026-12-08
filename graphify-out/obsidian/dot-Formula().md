---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 136"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# .Formula()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:108](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:108)

```cpp
  explicit Formula(const std::string& text) {
    bool note = false;
    for (const char c : text.substr(text.find('=') + 1)) {
      note = c == '\n' ? false : note || c == '#';
      if (!note && std::isspace(static_cast<unsigned char>(c)) == 0) text_ += c;
    }
  }
```
<!-- context:end -->

## Connections
- [[Formula_1]] - `method` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136