---
source_file: "src/core/json_value.cpp"
type: "code"
community: "Community 110"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_110
---

# .word()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:73)

```cpp
  bool word(std::string_view expected) {
    if (text_.substr(at_, expected.size()) != expected) {
      return fail("this is not a JSON value");
    }
    at_ += expected.size();
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[evaluate()_3]] - `calls` [INFERRED]
- [[string_view_33]] - `references` [EXTRACTED]
- [[vote()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_110