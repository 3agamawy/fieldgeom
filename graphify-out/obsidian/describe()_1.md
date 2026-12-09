---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 219"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# describe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:39)

```cpp
std::string describe(const Node& n) {
  std::string s = std::string(kind_name(n.kind)) + " #" + std::to_string(n.id.v);
  if (!n.name.empty()) {
    s += " \"" + n.name + "\"";
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[Graphvalidate()]] - `calls` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[check_node()]] - `calls` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[kind_name()]] - `calls` [EXTRACTED]
- [[string_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219