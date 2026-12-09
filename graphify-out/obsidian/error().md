---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 219"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:47)

```cpp
Diagnostic error(const Node& n, std::string_view code, std::string message, std::string effect) {
  Diagnostic d;
  d.severity = Severity::Error;
  d.code = std::string(code);
  d.entity_id = n.id.v;
  d.entity_type = std::string(kind_name(n.kind));
  d.message = std::move(message);
  d.effect = std::move(effect);
  return d;
}
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graphvalidate()]] - `calls` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[check_node()]] - `calls` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[kind_name()]] - `calls` [EXTRACTED]
- [[string_46]] - `references` [EXTRACTED]
- [[string_view_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219