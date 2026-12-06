---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L408"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .small()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:408](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:408)

```cpp
  // A whole number that fits 32 bits: the number of a face.
  bool small(const JsonValue& v, const std::string& what, std::uint32_t& out) {
    if (v.type != Type::Number || !v.is_count || v.count > 0xffffffffULL) {
      fail("shape.value", v.line, what + " must be a whole number from 0");
      return false;
    }
    out = static_cast<std::uint32_t>(v.count);
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-feature()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names