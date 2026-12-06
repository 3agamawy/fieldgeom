---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L386"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .scalars()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:386](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:386)

```cpp
  // A list of numbers, each a number or {"param": id}.
  bool scalars(const JsonValue& list, const std::string& who, std::vector<Scalar>& out) {
    bool good = true;
    for (const JsonValue& arg : list.items) {
      if (arg.type == Type::Number) {
        out.emplace_back(arg.number);
        continue;
      }
      std::uint64_t to = 0;
      if (arg.type == Type::Object && arg.members.size() == 1 && arg.get("param") != nullptr &&
          id(*arg.get("param"), "a parameter used by " + who, to)) {
        out.emplace_back(ParamId{to});
        continue;
      }
      fail("shape.value", arg.line,
           "a number of " + who + " must be a number or {\"param\": id}, but is " +
               type_name(arg.type));
      good = false;
    }
    return good;
  }
```
<!-- context:end -->

## Connections
- [[dot-datum()]] - `calls` [EXTRACTED]
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-node()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[Scalar]] - `references` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[type_name()]] - `calls` [EXTRACTED]
- [[vector_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names