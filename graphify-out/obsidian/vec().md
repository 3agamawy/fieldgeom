---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# vec()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:99)

```cpp
Vec3 vec(const JsonValue* v, const char* what) {
  if (v == nullptr || v->type != JsonValue::Type::Array || v->items.size() != 3) {
    throw Refused(400, std::string(what) + " is not three numbers");
  }
  return {number(&v->items[0], what), number(&v->items[1], what), number(&v->items[2], what)};
}
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-curvature()]] - `calls` [EXTRACTED]
- [[dot-dfm()_1]] - `calls` [EXTRACTED]
- [[dot-direct()]] - `calls` [EXTRACTED]
- [[dot-edit()_2]] - `calls` [EXTRACTED]
- [[dot-pick()]] - `calls` [EXTRACTED]
- [[dot-probe()_4]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122