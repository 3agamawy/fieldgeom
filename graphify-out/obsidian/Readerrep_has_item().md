---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L649"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::rep_has_item()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::rep_has_item` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:649](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:649)

```cpp
bool Reader::rep_has_item(Inst rep, Inst item) {
  const auto [it, fresh] = rep_items_.try_emplace(rep);
  if (fresh) {
    for (const Value& v : list(get(rep, a_.rep_items))) {
      const Inst t = target(&v);
      if (t != kNoInst) it->second.insert(t);
    }
  }
  return it->second.count(item) != 0;
}
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-target()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan