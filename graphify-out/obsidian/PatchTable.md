---
source_file: "apps/fg/view.h"
type: "code"
community: "Community 247"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_247
---

# PatchTable

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::PatchTable` · in [[view.h]] · [apps/fg/view.h:58](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:58)

```cpp
// Every face that results name, once. Number 0 stands for "none".
class PatchTable {
 public:
  std::uint32_t index(const eval::PatchId& p);
  const std::vector<eval::PatchId>& list() const { return list_; }  // number 1 comes first

 private:
  std::map<std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>, std::uint32_t> index_;
  std::vector<eval::PatchId> list_;
};
```
<!-- context:end -->

## Connections
- [[dot-index()]] - `method` [EXTRACTED]
- [[dot-list()_3]] - `method` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[PatchTableindex()]] - `method` [EXTRACTED]
- [[map_7]] - `references` [EXTRACTED]
- [[tuple_1]] - `references` [EXTRACTED]
- [[uint32_t_47]] - `references` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]
- [[vector_59]] - `references` [EXTRACTED]
- [[view.h]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `references` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_247