---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 260"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
---

# .values()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::values` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:160](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:160)

```cpp
  static void values(int n, double t, double* to) {
    const patch::Basis b(n, t);
    std::copy(b.b[0], b.b[0] + n + 1, to);
  }
```
<!-- context:end -->

## Connections
- [[dot-PatchExport()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260