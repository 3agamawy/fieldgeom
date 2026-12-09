---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# kFit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:146)

```cpp
  static constexpr std::size_t kMostParts = 32;        // unless that makes more parts than this
  static constexpr double kFit = 5e-5;    // cut until a piece is this near to the face,
```
<!-- context:end -->

## Connections
- [[PatchExport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26