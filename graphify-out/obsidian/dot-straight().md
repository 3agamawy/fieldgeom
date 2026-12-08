---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .straight()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::straight` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:197](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:197)

```cpp
  static bool straight(double on, double flat) { return on <= kStray && flat <= 20.0 * kStray; }
```
<!-- context:end -->

## Connections
- [[dot-simplify()]] - `calls` [EXTRACTED]
- [[dot-walk()_2]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155