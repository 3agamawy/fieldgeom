---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L153"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# kUneven

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:153](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:153)

```cpp
  static constexpr double kLooseUneven = 5.0;   // cut once more past that, only to fit the face
  static constexpr std::size_t kFewest = 1024;  // pieces that any face may have
  static constexpr double kUneven = 0.15;       // cut until the second derivatives change by less
```
<!-- context:end -->

## Connections
- [[PatchExport]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26