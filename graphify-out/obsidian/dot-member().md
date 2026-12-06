---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L254"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .member()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:254](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:254)

```cpp
  // The member with this name when it has the right type. Null, with the reason reported, when
  // it has another type or when it is required and missing.
  const JsonValue* member(const JsonValue& object, const std::string& who, std::string_view name,
                          Type type, bool required) {
    const JsonValue* v = object.get(name);
    if (v == nullptr) {
      if (required) {
        fail("shape.missing", object.line, who + " has no \"" + std::string(name) + "\" member");
      }
      return nullptr;
    }
    if (v->type != type) {
      fail("shape.value", v->line,
           "\"" + std::string(name) + "\" of " + who + " must be " + type_name(type) + ", but is " +
               type_name(v->type));
      return nullptr;
    }
    return v;
  }
```
<!-- context:end -->

## Connections
- [[dot-datum()]] - `calls` [EXTRACTED]
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-feature()]] - `calls` [EXTRACTED]
- [[dot-node()]] - `calls` [EXTRACTED]
- [[dot-param()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[Type]] - `references` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[string_view_1]] - `references` [EXTRACTED]
- [[type_name()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names