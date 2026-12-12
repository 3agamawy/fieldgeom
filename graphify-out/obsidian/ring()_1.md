---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 397"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_397
---

# ring()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:72)

```cpp
// A torus has no spans in closed form here: every ray is followed step by step.
Part ring() {
  Graph g;
  const NodeId torus = g.add(Kind::Torus, {}, {40.0, 12.0});
  const NodeId box = g.add(Kind::Box, {}, {20.0, 20.0, 8.0});
  return made("ring", g, g.add(Kind::Union, {torus, box}, {}));
}
```
<!-- context:end -->

## Connections
- [[Part_7]] - `references` [EXTRACTED]
- [[TEST()_40]] - `calls` [EXTRACTED]
- [[made()_4]] - `calls` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_397