---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::up` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:156)

```cpp
  static float up(double x) { return IntervalMath<float>::up(static_cast<float>(x)); }
```
<!-- context:end -->

## Connections
- [[dot-cut()_2]] - `calls` [EXTRACTED]
- [[dot-grow()_4]] - `calls` [EXTRACTED]
- [[dot-trim()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26