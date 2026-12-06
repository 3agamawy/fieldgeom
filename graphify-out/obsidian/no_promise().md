---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# no_promise()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:34)

```cpp
// What a node that cannot be used promises: nothing.
DistanceClass no_promise() {
  return {DistanceKind::Unknown, DistanceKind::Unknown, std::numeric_limits<double>::infinity(),
          false};
}
```
<!-- context:end -->

## Connections
- [[dot-input()]] - `calls` [EXTRACTED]
- [[dot-of()]] - `calls` [EXTRACTED]
- [[dot-offset()_1]] - `calls` [EXTRACTED]
- [[dot-rule()]] - `calls` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds