---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L210"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::enum_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::enum_text` · in [[reader.cpp]] · [src/step/reader.cpp:210](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:210)

```cpp
std::string_view Reader::enum_text(const Value* v) const {
  if (v == nullptr || v->kind != ValueKind::Enum) return {};
  return file_.enum_name(*v);
}
```
<!-- context:end -->

## Connections
- [[dot-enum_name()]] - `calls` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records