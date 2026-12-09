---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L530"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# errors_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:530](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:530)

```cpp
  std::size_t first_;                 // its first piece
  std::vector<Box3> boxes_;           // of its pieces
  std::vector<double> errors_;        // and how far they may be off
```
<!-- context:end -->

## Connections
- [[PatchExport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26