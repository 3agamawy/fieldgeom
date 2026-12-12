---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L578"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# round_kind_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:578](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:578)

```cpp
std::string_view round_kind_name(RoundKind k) {
  switch (k) {
    case RoundKind::Hole:
      return "hole";
    case RoundKind::Countersink:
      return "countersink";
    case RoundKind::Seat:
      return "seat";
    case RoundKind::Boss:
      return "boss";
    case RoundKind::Cone:
      return "cone";
    case RoundKind::RoundWall:
      return "round_wall";
  }
  return "round_wall";
}
```
<!-- context:end -->

## Connections
- [[RoundKind]] - `references` [EXTRACTED]
- [[plan_edit()]] - `calls` [INFERRED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]
- [[write_members()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306