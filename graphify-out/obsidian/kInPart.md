---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# kInPart

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:144)

```cpp
  static constexpr std::size_t kMostPieces = 200'000;  // past that nothing is cut any more
  static constexpr std::size_t kInPart = 256;          // pieces in a part of the face,
```
<!-- context:end -->

## Connections
- [[PatchExport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26