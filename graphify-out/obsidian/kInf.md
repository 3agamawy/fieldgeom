---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# kInf

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:149](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:149)

```cpp
  static constexpr double kStill = 2e-4;  // and give up on one that stays farther away than this
  static constexpr double kInf = std::numeric_limits<double>::infinity();
```
<!-- context:end -->

## Connections
- [[PatchExport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26