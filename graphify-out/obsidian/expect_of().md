---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L242"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# expect_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:242](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:242)

```cpp
Expect expect_of(std::string_view kind, std::string_view role) {
  if (const KindRule* k = kind_rule(kind)) {
    for (const RoleRule& r : k->roles) {
      if (r.role == role) {
        return r.expect;
      }
    }
  }
  return Expect::Some;
}
```
<!-- context:end -->

## Connections
- [[Expect]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[kind_rule()]] - `calls` [EXTRACTED]
- [[string_view_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers