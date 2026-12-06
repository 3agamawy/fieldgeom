---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::target()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::target` · in [[reader.cpp]] · [src/step/reader.cpp:169](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:169)

```cpp
Inst Reader::target(const Value* v) const {
  if (v == nullptr || v->kind != ValueKind::Ref) return kNoInst;
  const std::int64_t t = file_.target(*v);
  return t < 0 ? kNoInst : static_cast<Inst>(t);
}
```
<!-- context:end -->

## Connections
- [[dot-target()_1]] - `calls` [INFERRED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records