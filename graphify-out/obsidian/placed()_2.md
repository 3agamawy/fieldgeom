---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# placed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:144)

```cpp
Vec3 placed(const Frame3& f, double scale, Vec3 q) {
  return scale * (f.origin + q.x * f.x + q.y * f.y + q.z * f.z);
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts