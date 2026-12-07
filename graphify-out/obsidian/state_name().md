---
source_file: "src/feature/check.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L414"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# state_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:414](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:414)

```cpp
std::string_view state_name(State s) {
  switch (s) {
    case State::Ok:
      return "ok";
    case State::Changed:
      return "changed";
    case State::Broken:
      return "broken";
    case State::NotChecked:
      return "not checked";
    case State::Waiting:
      return "waiting";
    case State::Missing:
      return "missing";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[State_2]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[string_view_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders