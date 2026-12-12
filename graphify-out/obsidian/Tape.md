---
source_file: "src/view/spans.h"
type: "code"
community: "Community 249"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# Tape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::spans::Tape` · in [[spans.h]] · [src/view/spans.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.h:25)

```cpp
struct Tape {
  std::vector<Piece> pieces;
  std::vector<compile::Instr> tape;
};
```
<!-- context:end -->

## Connections
- [[Instr]] - `references` [EXTRACTED]
- [[Piece_3]] - `references` [EXTRACTED]
- [[follow()_3]] - `references` [EXTRACTED]
- [[pieces_8]] - `defines` [EXTRACTED]
- [[prepare()]] - `references` [EXTRACTED]
- [[spans.h]] - `contains` [EXTRACTED]
- [[tape_2]] - `defines` [EXTRACTED]
- [[vector_81]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249