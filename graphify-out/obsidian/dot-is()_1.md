---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 146"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .is()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:132](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:132)

```cpp
  bool is(std::size_t i, std::uint32_t kind) const {
    return !group_[i].used && group_[i].shape.kind == kind;
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[dot-find()_6]] - `calls` [EXTRACTED]
- [[dot-find_one()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[size_t_7]] - `references` [EXTRACTED]
- [[uint32_t_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146