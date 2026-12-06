---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Web Stack Licences"
location: "L225"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# Features::find_datum()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Features::find_datum` · in [[feature.cpp]] · [src/graph/feature.cpp:225](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:225)

```cpp
const Datum* Features::find_datum(DatumId id) const {
  const auto it = std::lower_bound(datums.begin(), datums.end(), id,
                                   [](const Datum& d, DatumId want) { return d.id < want; });
  return (it != datums.end() && it->id == id) ? &*it : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Datum]] - `references` [EXTRACTED]
- [[DatumId]] - `references` [EXTRACTED]
- [[Features]] - `method` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences