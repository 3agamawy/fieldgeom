---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::text` · in [[reader.cpp]] · [src/step/reader.cpp:205](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:205)

```cpp
std::string_view Reader::text(const Value* v) const {
  if (v == nullptr || v->kind != ValueKind::String) return {};
  return file_.string(*v);
}
```
<!-- context:end -->

## Connections
- [[dot-string()_1]] - `calls` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records