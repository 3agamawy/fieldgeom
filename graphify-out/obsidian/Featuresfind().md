---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Web Stack Licences"
location: "L219"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# Features::find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Features::find` · in [[feature.cpp]] · [src/graph/feature.cpp:219](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:219)

```cpp
const Feature* Features::find(FeatureId id) const {
  const auto it = std::lower_bound(list.begin(), list.end(), id,
                                   [](const Feature& f, FeatureId want) { return f.id < want; });
  return (it != list.end() && it->id == id) ? &*it : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Feature]] - `references` [EXTRACTED]
- [[FeatureId]] - `references` [EXTRACTED]
- [[Features]] - `method` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences