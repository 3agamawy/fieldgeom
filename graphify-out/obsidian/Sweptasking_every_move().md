---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L297"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# Swept::asking_every_move()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::asking_every_move` · in [[sweep.cpp]] · [src/sweep/sweep.cpp:297](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:297)

```cpp
std::shared_ptr<const Swept> Swept::asking_every_move() const {
  std::shared_ptr<Swept> out(new Swept(*this));
  out->cull_ = false;
  return out;
}
```
<!-- context:end -->

## Connections
- [[Swept_5]] - `references` [EXTRACTED]
- [[Swept]] - `method` [EXTRACTED]
- [[shared_ptr_45]] - `references` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40