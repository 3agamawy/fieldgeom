---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 370"
location: "L284"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_370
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
- [[dot-add()_6]] - `method` [EXTRACTED]
- [[hi_20]] - `defines` [EXTRACTED]
- [[lo_21]] - `defines` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_370