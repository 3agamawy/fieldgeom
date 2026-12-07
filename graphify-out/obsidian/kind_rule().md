---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L233"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# kind_rule()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:233](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:233)

```cpp
const KindRule* kind_rule(std::string_view kind) {
  for (const KindRule& k : kCatalogue) {
    if (k.kind == kind) {
      return &k;
    }
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[KindRule]] - `references` [EXTRACTED]
- [[expect_of()]] - `calls` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]
- [[validate()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers