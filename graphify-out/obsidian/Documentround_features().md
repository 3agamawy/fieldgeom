---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::round_features()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::round_features` · in [[document.cpp]] · [src/api/document.cpp:148](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:148)

```cpp
std::vector<RoundEntry> Document::round_features() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  std::vector<RoundEntry> out;
  const std::shared_ptr<const Scene>& first = scenes_[0];
  if (first == nullptr || first->faces != nullptr) return out;
  const feature::EditBook& book = books_[history_.at()];
  const compile::Resources where = resources(*first);
  for (std::uint32_t s = 0; s < first->solids.size(); ++s) {
    const feature::RoundFeatures& list = recognised(s);
    for (std::uint32_t i = 0; i < list.list.size(); ++i) {
      RoundEntry e;
      e.solid = s;
      e.index = i;
      e.feature = list.list[i];
      e.radius = e.feature.radius;
      const std::size_t known = feature::find_edit(book, first->solids[s].node, e.feature);
      if (known < book.edits.size()) {
        e.edited = true;
        e.removed = book.edits[known].removed;
        e.radius = book.edits[known].radius;
        e.shift = book.edits[known].shift;
        e.status = feature::status(history_.head(), book, known, where);
      }
      out.push_back(std::move(e));
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-at()_6]] - `calls` [INFERRED]
- [[dot-head()]] - `calls` [INFERRED]
- [[dot-recognised()]] - `calls` [EXTRACTED]
- [[Document]] - `method` [EXTRACTED]
- [[RoundEntry_3]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[resources_1]] - `calls` [INFERRED]
- [[vector_110]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378