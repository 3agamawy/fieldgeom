---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# cone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[oracle_test.cpp]] · [tests/oracle_test.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp:46)

```cpp
// A cone along z: radius r0 at z0 and r1 at z1.
NodeId cone(Graph& g, double x, double y, double z0, double r0, double z1, double r1) {
  const NodeId c = g.add(Kind::Cone, {}, {2.0 * r0, 2.0 * r1, z1 - z0});
  return g.add(Kind::Transform, {c}, {x, y, (z0 + z1) / 2.0});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity