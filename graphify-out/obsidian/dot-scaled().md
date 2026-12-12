---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .scaled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::scaled` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:128)

```cpp
  double scaled(const double* a, const double* b) const {
    return hypot2(f_.scale_[0] * (a[0] - b[0]), f_.scale_[1] * (a[1] - b[1]));
  }
```
<!-- context:end -->

## Connections
- [[dot-join()_3]] - `calls` [EXTRACTED]
- [[dot-settle()_2]] - `calls` [EXTRACTED]
- [[dot-simplify()]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_155