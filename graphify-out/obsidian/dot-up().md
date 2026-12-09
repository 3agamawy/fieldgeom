---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 259"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# .up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::up` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:157](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:157)

```cpp
  static float up(double x) {
    return std::nextafter(static_cast<float>(x), std::numeric_limits<float>::infinity());
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_1]] - `calls` [EXTRACTED]
- [[dot-grow()_4]] - `calls` [EXTRACTED]
- [[dot-trim()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259