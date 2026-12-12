---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 57"
location: "L172"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# Stock::zone_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::zone_of` · in [[stock.cpp]] · [src/process/stock.cpp:172](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:172)

```cpp
SurfaceRole Stock::zone_of(PatchId record, std::uint64_t state) const {
  if (record.role() != SurfaceRole::SweptCut || state > moves_) {
    return SurfaceRole::None;
  }
  const std::vector<Cut> sweeps = parts(state, true);
  if (record.parent_b() >= sweeps.size()) {
    return SurfaceRole::None;
  }
  const auto& stages = sweeps[record.parent_b()].swept->tool().stages;
  return record.parent_a() < stages.size() ? stages[record.parent_a()].role : SurfaceRole::None;
}
```
<!-- context:end -->

## Connections
- [[dot-parent_a()]] - `calls` [INFERRED]
- [[dot-parent_b()]] - `calls` [INFERRED]
- [[dot-parts()]] - `calls` [EXTRACTED]
- [[dot-role()_1]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[SurfaceRole]] - `references` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57