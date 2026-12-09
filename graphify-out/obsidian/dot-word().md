---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 265"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_265
---

# .word()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:126)

```cpp
  bool word(const std::string& w) {
    if (text_.compare(i_, w.size(), w) != 0) return false;
    i_ += w.size();
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-atom()]] - `calls` [EXTRACTED]
- [[Formula_1]] - `method` [EXTRACTED]
- [[string_60]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_265