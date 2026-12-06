---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .object()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:116](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:116)

```cpp
  bool object(JsonValue& out, std::uint32_t depth) {
    if (depth >= limits_.max_depth) {
      return fail("more than " + std::to_string(limits_.max_depth) + " levels inside each other");
    }
    out.type = JsonValue::Type::Object;
    ++at_;
    skip_space();
    if (more() && peek() == '}') {
      ++at_;
      return true;
    }
    for (;;) {
      skip_space();
      if (!more() || peek() != '"') {
        return fail("a member name in quotes is expected");
      }
      std::string name;
      if (!string(name)) {
        return false;
      }
      if (out.get(name) != nullptr) {
        return fail("the name \"" + name + "\" is used twice in one object");
      }
      skip_space();
      if (!more() || peek() != ':') {
        return fail("a colon is expected after the name \"" + name + "\"");
      }
      ++at_;
      skip_space();
      JsonValue member;
      if (!value(member, depth + 1)) {
        return false;
      }
      out.members.emplace_back(std::move(name), std::move(member));
      skip_space();
      if (more() && peek() == ',') {
        ++at_;
        continue;
      }
      if (more() && peek() == '}') {
        ++at_;
        return true;
      }
      return fail(more() ? "a comma or a closing brace is expected"
                         : "the text ends inside an object");
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-more()]] - `calls` [EXTRACTED]
- [[dot-peek()_1]] - `calls` [EXTRACTED]
- [[dot-skip_space()_1]] - `calls` [EXTRACTED]
- [[dot-string()]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[uint32_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names