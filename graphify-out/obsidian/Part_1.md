---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 343"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_343
---

# Part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::trial::Part` · in [[freeform_trial.h]] · [bench/freeform_trial.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h:57)

```cpp
struct Part {
  double centre[3];
  std::vector<Piece> pieces;
  std::vector<Node> nodes;
  std::vector<Side> sides;
  std::vector<SideNode> side_nodes;
};
```
<!-- context:end -->

## Connections
- [[Node_2]] - `references` [EXTRACTED]
- [[Piece_1]] - `references` [EXTRACTED]
- [[Side]] - `references` [EXTRACTED]
- [[SideNode]] - `references` [EXTRACTED]
- [[centre_7]] - `defines` [EXTRACTED]
- [[freeform_trial.h]] - `contains` [EXTRACTED]
- [[nodes_4]] - `defines` [EXTRACTED]
- [[pieces_6]] - `defines` [EXTRACTED]
- [[side_nodes_1]] - `defines` [EXTRACTED]
- [[sides_3]] - `defines` [EXTRACTED]
- [[vector_88]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_343