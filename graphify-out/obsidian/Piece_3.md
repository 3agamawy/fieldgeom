---
source_file: "src/view/spans.h"
type: "code"
community: "Community 215"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_215
---

# Piece

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::spans::Piece` · in [[spans.h]] · [src/view/spans.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.h:18)

```cpp
struct Piece {
  compile::LeafKind kind = compile::LeafKind::Sphere;
  prim::Params params{};
  double m[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};  // world to its own frame
  double c[3] = {0.0, 0.0, 0.0};
};
```
<!-- context:end -->

## Connections
- [[LeafKind]] - `references` [EXTRACTED]
- [[Params_3]] - `references` [EXTRACTED]
- [[Tape]] - `references` [EXTRACTED]
- [[c_3]] - `defines` [EXTRACTED]
- [[kind_15]] - `defines` [EXTRACTED]
- [[m_2]] - `defines` [EXTRACTED]
- [[params_2]] - `defines` [EXTRACTED]
- [[spans.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_215