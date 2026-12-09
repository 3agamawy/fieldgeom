---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 272"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_272
---

# type_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[history.cpp]] · [src/graph/history.cpp:130](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp:130)

```cpp
std::string_view type_of(const Command& command) { return std::visit(TypeOf{}, command); }
```
<!-- context:end -->

## Connections
- [[Command]] - `references` [EXTRACTED]
- [[Historyapply()]] - `calls` [EXTRACTED]
- [[apply()]] - `calls` [EXTRACTED]
- [[history.cpp]] - `contains` [EXTRACTED]
- [[string_view_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_272