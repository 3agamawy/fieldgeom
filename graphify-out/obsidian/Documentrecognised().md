---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 258"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# Document::recognised()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::recognised` · in [[document.cpp]] · [src/api/document.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:134)

```cpp
const feature::RoundFeatures& Document::recognised(std::uint32_t solid) const {
  const std::shared_ptr<const Scene>& first = scenes_[0];
  if (recognised_.empty()) {
    recognised_.resize(first->solids.size());
    recognised_done_.assign(first->solids.size(), 0);
  }
  if (recognised_done_[solid] == 0) {
    const SceneSolid& s = first->solids[solid];
    recognised_[solid] = feature::recognise(first->import.parts[s.part].model, s.solid, *s.set);
    recognised_done_[solid] = 1;
  }
  return recognised_[solid];
}
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258