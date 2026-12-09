---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# relation_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:166)

```cpp
std::string_view relation_name(RelationKind k) {
  switch (k) {
    case RelationKind::Owns:
      return "owns";
    case RelationKind::DependsOn:
      return "depends_on";
    case RelationKind::AdjacentTo:
      return "adjacent_to";
    case RelationKind::PatternOf:
      return "pattern_of";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[dot-feature()]] - `calls` [INFERRED]
- [[RelationKind]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]
- [[to_json()_1]] - `calls` [INFERRED]
- [[validate()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers