---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L278"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::src()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::src` · in [[reader.cpp]] · [src/step/reader.cpp:278](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:278)

```cpp
SourceRef Reader::src(Inst i) const {
  SourceRef s;
  s.entity_id = id(i);
  if (principal_[i] != Ent::None) s.entity_type = schema_.info(principal_[i]).name;
  return s;
}
```
<!-- context:end -->

## Connections
- [[dot-info()_3]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records