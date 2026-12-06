---
source_file: "src/step/schema.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# table_error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[schema.cpp]] · [src/step/schema.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:60)

```cpp
[[noreturn]] void table_error(std::string_view what, std::string_view a, std::string_view b) {
  std::fprintf(stderr, "fieldgeom: STEP entity table: %.*s %.*s %.*s\n",
               static_cast<int>(what.size()), what.data(), static_cast<int>(a.size()), a.data(),
               static_cast<int>(b.size()), b.data());
  std::abort();
}
```
<!-- context:end -->

## Connections
- [[dot-attr()]] - `calls` [EXTRACTED]
- [[SchemaSchema()]] - `calls` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[string_view_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan