---
source_file: "bench/face_work.cpp"
type: "code"
community: "Community 57"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_work.cpp]] · [bench/face_work.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/bench/face_work.cpp:33)

```cpp
Key key(const fg::eval::PatchId& p) { return {p.node(), p.face(), p.instance()}; }
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[Key_4]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[face_work.cpp]] - `contains` [EXTRACTED]
- [[main()_12]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57