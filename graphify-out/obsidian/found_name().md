---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L398"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# found_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:398](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:398)

```cpp
std::string_view found_name(Found f) {
  switch (f) {
    case Found::ByName:
      return "by name";
    case Found::Waiting:
      return "waiting";
    case Found::Missing:
      return "missing";
    case Found::NotFound:
      return "not found";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[Found_10]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[string_view_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers