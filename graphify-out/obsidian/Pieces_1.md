---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# Pieces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:80)

```cpp
// The pieces of an edit: what takes the imported feature away, and what makes it again with the
// radius and the place asked for.
struct Pieces {
  std::vector<Piece> plugs;
  std::vector<Piece> makers;
};
```
<!-- context:end -->

## Connections
- [[Piece_5]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[makers]] - `defines` [EXTRACTED]
- [[pieces()]] - `references` [EXTRACTED]
- [[plugs]] - `defines` [EXTRACTED]
- [[vector_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172