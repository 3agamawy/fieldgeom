---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L207"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# expect_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:207](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:207)

```cpp
std::string_view expect_name(Expect e) {
  switch (e) {
    case Expect::Some:
      return "shows somewhere";
    case Expect::Ring:
      return "shows all the way round";
    case Expect::None:
      return "shows nowhere";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[Expect]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers