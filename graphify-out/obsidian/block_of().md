---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L192"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# block_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:192](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:192)

```cpp
// The block of two cells a side that a cell is in.
Cell block_of(const Cell& c) { return {c.i >> 1, c.j >> 1, c.k >> 1}; }
```
<!-- context:end -->

## Connections
- [[Cell_6]] - `references` [EXTRACTED]
- [[near_another_face()]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246