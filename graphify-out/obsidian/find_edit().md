---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# find_edit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:197](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:197)

```cpp
std::size_t find_edit(const EditBook& book, NodeId solid, const RoundFeature& feature) {
  for (std::size_t i = 0; i < book.edits.size(); ++i) {
    if (book.edits[i].solid == solid && book.edits[i].imported.faces == feature.faces) return i;
  }
  return book.edits.size();
}
```
<!-- context:end -->

## Connections
- [[EditBook]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[plan_edit()]] - `calls` [EXTRACTED]
- [[size_t_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172