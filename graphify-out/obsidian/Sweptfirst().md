---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L290"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# Swept::first()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::first` · in [[sweep.cpp]] · [src/sweep/sweep.cpp:290](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:290)

```cpp
std::shared_ptr<const Swept> Swept::first(std::size_t count) const {
  if (count == 0 || count > moves_.size()) {
    return nullptr;
  }
  return make(tool_, std::vector<Move>(moves_.begin(), moves_.begin() + static_cast<long>(count)));
}
```
<!-- context:end -->

## Connections
- [[dot-make()_1]] - `calls` [EXTRACTED]
- [[Swept_5]] - `references` [EXTRACTED]
- [[Swept]] - `method` [EXTRACTED]
- [[shared_ptr_45]] - `references` [EXTRACTED]
- [[size_t_54]] - `references` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40