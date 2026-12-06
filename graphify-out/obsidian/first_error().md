---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L210"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# first_error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:210](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:210)

```cpp
std::string first_error(std::initializer_list<std::string> errors) {
  for (const std::string& e : errors) {
    if (!e.empty()) {
      return e;
    }
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[check()]] - `calls` [EXTRACTED]
- [[initializer_list_1]] - `references` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[string_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders