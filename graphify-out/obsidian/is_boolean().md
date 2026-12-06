---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Byte Sources"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Byte_Sources
---

# is_boolean()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:29](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:29)

```cpp
bool is_boolean(Kind k) {
  return k == Kind::Union || k == Kind::Intersection || k == Kind::Difference;
}
```
<!-- context:end -->

## Connections
- [[dot-rule()]] - `calls` [EXTRACTED]
- [[Graphvalidate()]] - `calls` [EXTRACTED]
- [[Kind_10]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Byte_Sources