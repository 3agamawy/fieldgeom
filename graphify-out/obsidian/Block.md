---
source_file: "tests/eval_test.cpp"
type: "code"
community: "Community 219"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# Block

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[eval_test.cpp]] · [tests/eval_test.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:51)

```cpp
// The block of P2 criterion 25: 40 x 30 x 12 with a 10 mm hole through it along z.
struct Block {
  Graph g;
  NodeId block;
  NodeId hole;
  NodeId part;
};
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[block_2]] - `defines` [EXTRACTED]
- [[block_with_hole()_1]] - `references` [EXTRACTED]
- [[eval_test.cpp]] - `contains` [EXTRACTED]
- [[g_3]] - `defines` [EXTRACTED]
- [[hole_1]] - `defines` [EXTRACTED]
- [[part_11]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219