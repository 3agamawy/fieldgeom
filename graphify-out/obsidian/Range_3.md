---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 340"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_340
---

# Range

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::Range` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:133)

```cpp
  // A product of two derivatives: its value in the middle, the most it can differ from that, and
  // how much of that goes with s and with t.
  struct Range {
    double middle = 0.0;
    double off = 0.0;
    double with[2] = {0.0, 0.0};
  };
```
<!-- context:end -->

## Connections
- [[dot-product()_2]] - `references` [EXTRACTED]
- [[PatchExport]] - `contains` [EXTRACTED]
- [[middle_2]] - `defines` [EXTRACTED]
- [[off_6]] - `defines` [EXTRACTED]
- [[with_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_340