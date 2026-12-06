---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# cylinder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[oracle_test.cpp]] · [tests/oracle_test.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp:41)

```cpp
NodeId cylinder(Graph& g, double x, double y, double z0, double z1, double radius) {
  const NodeId c = g.add(Kind::Cylinder, {}, {2.0 * radius, z1 - z0});
  return g.add(Kind::Transform, {c}, {x, y, (z0 + z1) / 2.0});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity