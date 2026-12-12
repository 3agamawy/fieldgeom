---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:93)

```cpp
double number(const JsonValue* v, const char* what) {
  if (v == nullptr || v->type != JsonValue::Type::Number || !std::isfinite(v->number)) {
    throw Refused(400, std::string(what) + " is not a number");
  }
  return v->number;
}
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-dfm()_1]] - `calls` [EXTRACTED]
- [[dot-direct()]] - `calls` [EXTRACTED]
- [[dot-edit()_2]] - `calls` [EXTRACTED]
- [[dot-set()_3]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[dot-surface()_6]] - `calls` [EXTRACTED]
- [[dot-witnesses()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122