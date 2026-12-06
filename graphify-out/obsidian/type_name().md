---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# type_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:47)

```cpp
const char* type_name(Type t) {
  switch (t) {
    case Type::Null:
      return "null";
    case Type::Bool:
      return "true or false";
    case Type::Number:
      return "a number";
    case Type::String:
      return "text";
    case Type::Array:
      return "a list";
    case Type::Object:
      return "an object";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-scalars()]] - `calls` [EXTRACTED]
- [[Type]] - `references` [EXTRACTED]
- [[shape.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names