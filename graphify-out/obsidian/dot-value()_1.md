---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:81)

```cpp
  bool value(JsonValue& out, std::uint32_t depth) {
    out = JsonValue{};
    out.line = line_;
    if (!more()) {
      return fail("the text ends where a value is expected");
    }
    const char c = peek();
    if (c == '{') {
      return object(out, depth);
    }
    if (c == '[') {
      return array(out, depth);
    }
    if (c == '"') {
      out.type = JsonValue::Type::String;
      return string(out.text);
    }
    if (c == 't') {
      out.type = JsonValue::Type::Bool;
      out.flag = true;
      return word("true");
    }
    if (c == 'f') {
      out.type = JsonValue::Type::Bool;
      return word("false");
    }
    if (c == 'n') {
      return word("null");
    }
    if (c == '-' || (c >= '0' && c <= '9')) {
      return number(out);
    }
    return fail("this is not a JSON value");
  }
```
<!-- context:end -->

## Connections
- [[dot-array()]] - `calls` [EXTRACTED]
- [[dot-document()]] - `calls` [EXTRACTED]
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-more()]] - `calls` [EXTRACTED]
- [[dot-number()_2]] - `calls` [EXTRACTED]
- [[dot-object()]] - `calls` [EXTRACTED]
- [[dot-peek()_1]] - `calls` [EXTRACTED]
- [[dot-string()]] - `calls` [EXTRACTED]
- [[dot-word()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names