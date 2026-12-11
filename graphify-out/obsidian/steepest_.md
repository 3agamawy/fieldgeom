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

# steepest_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:530](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:530)

```cpp
  Stretch2 leaf_{};                   // the one that is being cut
  std::vector<std::size_t> at_side_;  // the pieces at the sides of their leaves
  float steepest_ = 0.0F;
```
<!-- context:end -->

## Connections
- [[PatchExport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26