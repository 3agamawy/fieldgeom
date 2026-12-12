---
source_file: "apps/fg/simulate.cpp"
type: "code"
community: "Community 97"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# numbers()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulate.cpp]] · [apps/fg/simulate.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/simulate.cpp:60)

```cpp
std::vector<double> numbers(const JsonValue* v, const std::string& what) {
  std::vector<double> out;
  for (const JsonValue& i : list(v, what).items) out.push_back(number(&i, what));
  return out;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[number()_10]] - `calls` [EXTRACTED]
- [[place_of()]] - `calls` [EXTRACTED]
- [[simulate()_1]] - `calls` [EXTRACTED]
- [[simulate.cpp]] - `contains` [EXTRACTED]
- [[string_137]] - `references` [EXTRACTED]
- [[vector_152]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97