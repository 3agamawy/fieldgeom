---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 259"
location: "L312"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# .flat()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::flat` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:312](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:312)

```cpp
  double flat(double x, int k) const {
    const std::vector<double>& cuts = k == 0 ? s_.ku : s_.kv;
    return (x - 0.5 * (cuts.front() + cuts.back())) * f_.scale_[k];
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_1]] - `calls` [EXTRACTED]
- [[dot-trim()]] - `calls` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259