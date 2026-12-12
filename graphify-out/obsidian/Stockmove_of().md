---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 57"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# Stock::move_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::move_of` · in [[stock.cpp]] · [src/process/stock.cpp:161](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:161)

```cpp
std::uint64_t Stock::move_of(PatchId record, std::uint64_t state) const {
  if (record.role() != SurfaceRole::SweptCut || state > moves_) {
    return 0;
  }
  const std::vector<Cut> sweeps = parts(state, true);
  if (record.parent_b() >= sweeps.size()) {
    return 0;
  }
  return sweeps[record.parent_b()].first + record.op_id();
}
```
<!-- context:end -->

## Connections
- [[dot-op_id()]] - `calls` [INFERRED]
- [[dot-parent_b()]] - `calls` [INFERRED]
- [[dot-parts()]] - `calls` [EXTRACTED]
- [[dot-role()_1]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57