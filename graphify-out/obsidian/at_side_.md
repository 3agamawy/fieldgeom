---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L532"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# at_side_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:532](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:532)

```cpp
  std::vector<double> errors_;        // and how far they may be off
  Stretch2 leaf_{};                   // the one that is being cut
  std::vector<std::size_t> at_side_;  // the pieces at the sides of their leaves
```
<!-- context:end -->

## Connections
- [[PatchExport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26