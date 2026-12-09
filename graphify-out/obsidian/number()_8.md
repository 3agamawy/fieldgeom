---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:46)

```cpp
double number(const JsonValue* v, const std::string& what) {
  if (v == nullptr || v->type != Type::Number || !std::isfinite(v->number)) {
    throw Wrong{what + " is not a number"};
  }
  return v->number;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[number_or()]] - `calls` [EXTRACTED]
- [[numbers()]] - `calls` [EXTRACTED]
- [[simulate()_1]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]
- [[string_112]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97