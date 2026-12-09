---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 303"
location: "L287"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_303
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:287](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:287)

```cpp
  void add(double v) {
    lo = std::min(lo, v);
    hi = std::max(hi, v);
  }
```
<!-- context:end -->

## Connections
- [[Range_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_303