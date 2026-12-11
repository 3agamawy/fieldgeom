---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::down` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:155](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:155)

```cpp
  static float down(double x) { return IntervalMath<float>::down(static_cast<float>(x)); }
```
<!-- context:end -->

## Connections
- [[dot-grow()_4]] - `calls` [EXTRACTED]
- [[dot-trim()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26