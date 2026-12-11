---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 329"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_329
---

# EdgeKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::EdgeKind` · in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:16](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:16)

```cpp
enum EdgeKind : std::uint32_t {
  kLine,  // `radius` to both sides of `at`
  kArc,
  kSpace  // a ball that holds a piece of a curve where steps a and b meet
};
```
<!-- context:end -->

## Connections
- [[dot-blank()]] - `references` [EXTRACTED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[kArc]] - `case_of` [EXTRACTED]
- [[kLine_1]] - `case_of` [EXTRACTED]
- [[kSpace]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_329