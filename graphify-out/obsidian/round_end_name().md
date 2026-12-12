---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L608"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# round_end_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:608](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:608)

```cpp
std::string_view round_end_name(RoundEnd e) {
  switch (e) {
    case RoundEnd::Open:
      return "open";
    case RoundEnd::Flat:
      return "flat";
    case RoundEnd::Step:
      return "step";
    case RoundEnd::Widens:
      return "widens";
    case RoundEnd::Narrows:
      return "narrows";
    case RoundEnd::Wall:
      return "wall";
    case RoundEnd::Apex:
      return "apex";
    case RoundEnd::Other:
      return "other";
  }
  return "other";
}
```
<!-- context:end -->

## Connections
- [[RoundEnd]] - `references` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[string_view_27]] - `references` [EXTRACTED]
- [[write_members()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306