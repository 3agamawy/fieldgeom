---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 332"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_332
---

# tray()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm_test.cpp]] · [tests/dfm_test.cpp:132](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp:132)

```cpp
// A block of 40 x 30 x 20 with a pocket that leaves walls of 2 mm and a floor of 1.5 mm.
Part tray() {
  Graph g;
  const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
  const NodeId pocket = g.add(Kind::Box, {}, {36.0, 26.0, 20.5});
  const NodeId placed = g.add(Kind::Transform, {pocket}, {0.0, 0.0, 1.75});
  return made(g, g.add(Kind::Difference, {block, placed}, {}));
}
```
<!-- context:end -->

## Connections
- [[Part_4]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [EXTRACTED]
- [[dfm_test.cpp]] - `contains` [EXTRACTED]
- [[made()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_332