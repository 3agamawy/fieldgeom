---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L273"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .id()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:273](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:273)

```cpp
  // An id: a whole number from 1.
  bool id(const JsonValue& v, const std::string& what, std::uint64_t& out) {
    if (v.type != Type::Number || !v.is_count || v.count == 0) {
      fail("shape.value", v.line, what + " must be an id: a whole number from 1");
      return false;
    }
    out = v.count;
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[uint64_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names