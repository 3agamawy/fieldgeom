---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 301"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# cross2()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:30)

```cpp
double cross2(const double* a, const double* b, const double* p) {
  return (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]);
}
```
<!-- context:end -->

## Connections
- [[PatchFaceinside()]] - `calls` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301