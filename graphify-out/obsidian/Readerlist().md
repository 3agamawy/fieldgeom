---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L212"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::list()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::list` · in [[reader.cpp]] · [src/step/reader.cpp:212](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:212)

```cpp
std::span<const Value> Reader::list(const Value* v) const {
  if (v == nullptr) return {};
  return file_.items(*v);
}
```
<!-- context:end -->

## Connections
- [[dot-items()_1]] - `calls` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[span_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records