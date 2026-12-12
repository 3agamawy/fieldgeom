---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:113](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:113)

```cpp
  static Key key(const eval::PatchId& p) { return {p.node(), p.face(), p.instance()}; }
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-label()_2]] - `calls` [EXTRACTED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[Key_2]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145