---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 18"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
---

# .known()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:267)

```cpp
  // Refuses every member whose name is not in `names`.
  void known(const JsonValue& object, const std::string& who,
             std::initializer_list<std::string_view> names) {
    for (const auto& m : object.members) {
      bool found = false;
      for (const std::string_view name : names) {
        found = found || m.first == name;
      }
      if (!found) {
        fail("shape.unknown_member", m.second.line,
             who + " has a member \"" + m.first + "\", which this program does not know");
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-datum()]] - `calls` [EXTRACTED]
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-feature()]] - `calls` [EXTRACTED]
- [[dot-node()]] - `calls` [EXTRACTED]
- [[dot-param()]] - `calls` [EXTRACTED]
- [[dot-read()_2]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_2]] - `method` [EXTRACTED]
- [[initializer_list_1]] - `references` [EXTRACTED]
- [[string_40]] - `references` [EXTRACTED]
- [[string_view_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18