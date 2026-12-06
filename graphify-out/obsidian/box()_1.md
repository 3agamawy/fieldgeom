---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[oracle_test.cpp]] · [tests/oracle_test.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp:37)

```cpp
// A box between two corners, and a cylinder along z between two heights: the primitives of the
// graph are centred on the origin, so each is moved to its place.
NodeId box(Graph& g, double x0, double y0, double z0, double x1, double y1, double z1) {
  const NodeId b = g.add(Kind::Box, {}, {x1 - x0, y1 - y0, z1 - z0});
  return g.add(Kind::Transform, {b}, {(x0 + x1) / 2.0, (y0 + y1) / 2.0, (z0 + z1) / 2.0});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity