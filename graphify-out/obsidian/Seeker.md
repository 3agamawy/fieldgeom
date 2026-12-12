---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# Seeker

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:22)

```cpp
struct Seeker {
  std::size_t cell = 0;  // index into the list of cells that is being filled
  Step step = Step::Move;
  Vec3 at;           // where the field is asked next
  Vec3 point;        // the candidate
  eval::Sample got;  // the field's answer at the candidate
  int moves = 0;
};
```
<!-- context:end -->

## Connections
- [[Sample_26]] - `references` [EXTRACTED]
- [[Step_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_18]] - `defines` [EXTRACTED]
- [[cell_7]] - `defines` [EXTRACTED]
- [[got_1]] - `defines` [EXTRACTED]
- [[moves]] - `defines` [EXTRACTED]
- [[point_9]] - `defines` [EXTRACTED]
- [[size_t_35]] - `references` [EXTRACTED]
- [[step_5]] - `defines` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246