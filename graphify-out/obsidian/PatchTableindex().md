---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 57"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# PatchTable::index()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::PatchTable::index` · in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:148](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:148)

```cpp
std::uint32_t PatchTable::index(const eval::PatchId& p) {
  const auto [it, fresh] = index_.try_emplace({p.node(), p.face(), p.instance()}, 0U);
  if (fresh) {
    list_.push_back(p);
    it->second = static_cast<std::uint32_t>(list_.size());
  }
  return it->second;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[PatchTable]] - `method` [EXTRACTED]
- [[uint32_t_100]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57