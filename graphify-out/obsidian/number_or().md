---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# number_or()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:52)

```cpp
double number_or(const JsonValue& in, const char* name, double otherwise) {
  const JsonValue* const v = in.get(name);
  return v == nullptr ? otherwise : number(v, std::string("\"") + name + "\"");
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[number()_10]] - `calls` [EXTRACTED]
- [[simulate()_1]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97