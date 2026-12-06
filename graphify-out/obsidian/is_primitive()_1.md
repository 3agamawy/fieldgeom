---
source_file: "src/compile/compile.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# is_primitive()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:27)

```cpp
bool is_primitive(LeafKind k) { return static_cast<int>(k) <= static_cast<int>(LeafKind::Torus); }
```
<!-- context:end -->

## Connections
- [[LeafKind]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[leaf_eval()]] - `calls` [EXTRACTED]
- [[leaf_range()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types