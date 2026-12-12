---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 333"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_333
---

# same()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:37)

```cpp
bool same(const Interval& a, const Interval& b) { return a.lo() == b.lo() && a.hi() == b.hi(); }
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[Leaf_16]] - `references` [EXTRACTED]
- [[hi_20]] - `calls` [EXTRACTED]
- [[lo_21]] - `calls` [EXTRACTED]
- [[same()_4]] - `calls` [EXTRACTED]
- [[same_piece()]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_333