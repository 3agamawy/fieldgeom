---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# list()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:56)

```cpp
const JsonValue& list(const JsonValue* v, const std::string& what) {
  if (v == nullptr || v->type != Type::Array) throw Wrong{what + " is not a list"};
  return *v;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97