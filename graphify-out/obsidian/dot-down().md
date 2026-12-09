---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 259"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# .down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::down` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:154)

```cpp
  static float down(double x) {
    return std::nextafter(static_cast<float>(x), -std::numeric_limits<float>::infinity());
  }
```
<!-- context:end -->

## Connections
- [[dot-grow()_4]] - `calls` [EXTRACTED]
- [[dot-trim()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259