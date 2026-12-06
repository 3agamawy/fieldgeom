---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L164"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .array()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:164](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:164)

```cpp
  bool array(JsonValue& out, std::uint32_t depth) {
    if (depth >= limits_.max_depth) {
      return fail("more than " + std::to_string(limits_.max_depth) + " levels inside each other");
    }
    out.type = JsonValue::Type::Array;
    ++at_;
    skip_space();
    if (more() && peek() == ']') {
      ++at_;
      return true;
    }
    for (;;) {
      skip_space();
      JsonValue item;
      if (!value(item, depth + 1)) {
        return false;
      }
      out.items.push_back(std::move(item));
      skip_space();
      if (more() && peek() == ',') {
        ++at_;
        continue;
      }
      if (more() && peek() == ']') {
        ++at_;
        return true;
      }
      return fail(more() ? "a comma or a closing bracket is expected"
                         : "the text ends inside an array");
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-more()]] - `calls` [EXTRACTED]
- [[dot-peek()_1]] - `calls` [EXTRACTED]
- [[dot-skip_space()_1]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names