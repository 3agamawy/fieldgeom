---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 303"
location: "L284"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_303
---

# Range

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:284](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:284)

```cpp
struct Range {
  double lo = kInf;
  double hi = -kInf;
  void add(double v) {
    lo = std::min(lo, v);
    hi = std::max(hi, v);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-add()_4]] - `method` [EXTRACTED]
- [[hi_12]] - `defines` [EXTRACTED]
- [[lo_13]] - `defines` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_303