---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L282"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .param()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:282](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:282)

```cpp
  void param(const JsonValue& item, std::vector<Param>& params) {
    if (item.type != Type::Object) {
      fail("shape.value", item.line, "a parameter must be an object");
      return;
    }
    known(item, "a parameter", {"id", "name", "value"});
    Param p;
    const JsonValue* at = member(item, "a parameter", "id", Type::Number, true);
    if (at == nullptr || !id(*at, "the \"id\" of a parameter", p.id.v)) {
      return;
    }
    const std::string who = "parameter #" + std::to_string(p.id.v);
    if (!params.empty() && p.id.v <= params.back().id.v) {
      fail("shape.ids", at->line,
           who + " comes after #" + std::to_string(params.back().id.v) +
               ": parameters are listed by increasing id, each id once");
      return;
    }
    if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
      p.name = name->text;
    }
    const JsonValue* value = member(item, who, "value", Type::Number, true);
    if (value == nullptr) {
      return;
    }
    p.value = value->number;
    params.push_back(std::move(p));
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Param]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[vector_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names